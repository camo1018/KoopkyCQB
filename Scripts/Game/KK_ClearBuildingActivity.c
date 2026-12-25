class KK_InteriorAgentAssignment
{
	AIAgent m_Agent;
	ref KK_InteriorTarget m_Target;
	float m_fStartedAt;
	float m_fStillSince;
	float m_fLastTimerUpdate;
	float m_fLastOrderAt;
	float m_fBestDistance;
	float m_fBestPathDist;
	vector m_vStillPosition;
	IEntity m_DoorEntity;
	bool m_bClearsPoint;
	bool m_bHoldsDoor;
	bool m_bOuterStack;
	bool m_bFacingApplied;
	bool m_bWeaponUp;
	bool m_bRunSet;
	bool m_bReloadMove;
	bool m_bHadContact;
	bool m_bInsidePush;
	bool m_bHealHeld;
	bool m_bPassageStep;
	vector m_vPassageGoal;
	bool m_bPlanted;
	float m_fPlantUntil;
	float m_fContactSeenAt;
	vector m_vReloadGoal;
	ref array<vector> m_aRouteGoals = {};
	int m_iRouteIndex;

	void KK_InteriorAgentAssignment(
		notnull AIAgent agent,
		notnull KK_InteriorTarget target,
		float startedAt,
		vector startPosition)
	{
		m_Agent = agent;
		m_Target = target;
		m_fStartedAt = startedAt;
		m_fStillSince = startedAt;
		m_fLastTimerUpdate = startedAt;
		m_fLastOrderAt = startedAt;
		m_fBestDistance = vector.Distance(
			startPosition,
			target.m_vPosition
		);
		m_fBestPathDist = -1;
		m_vStillPosition = startPosition;
		m_bClearsPoint = true;
	}
}

class KK_ClearBuildingActivity : SCR_AIActivityBase
{
	protected KK_ClearBuildingWaypoint m_ClearWaypoint;
	protected SCR_AIGroup m_Group;
	protected AIPathfindingComponent m_Pathfinding;

	protected BaseBuilding m_Building;
	protected ref KK_BuildingInteriorPlan m_Plan;
	protected ref array<BaseBuilding> m_aBuildingCandidates = {};
	protected int m_iBuildingCandidateIndex;
	protected int m_iNavmeshLoadAttempts;

	protected ref array<ref KK_InteriorAgentAssignment>
		m_aAssignments = {};

	protected ref map<AIAgent, ref KK_FormationSplit> m_mSoloHandlers =
		new map<AIAgent, ref KK_FormationSplit>();

	protected ref map<AIAgent, float> m_mPerceptionFactors =
		new map<AIAgent, float>();

	// Agent key, world time gun ammo was first seen. -1 is still empty.
	protected ref map<AIAgent, float> m_mAmmoReleased =
		new map<AIAgent, float>();

	// Last spare node that was still a real hold. The nearest open point
	// flips between two nearby nodes as the squad center wobbles.
	protected ref map<AIAgent, ref KK_InteriorTarget> m_mSparePost =
		new map<AIAgent, ref KK_InteriorTarget>();

	// Waiting men line up outside the near wall. These are not clear
	// points, and the line is fixed from where the squad started.
	protected ref array<ref KK_InteriorTarget> m_aOuterSlots = {};
	protected vector m_vOuterApproach;
	protected vector m_vOuterCenter;
	protected vector m_vOuterOutward;
	protected vector m_vOuterAlong;
	protected bool m_bOuterApproachSet;
	protected bool m_bOuterBasisReady;

	protected ref map<AIAgent, vector> m_mLastMoveGoal =
		new map<AIAgent, vector>();

	protected ref map<AIAgent, float> m_mLastMoveAt =
		new map<AIAgent, float>();

	protected ref array<ref Shape> m_aDebugShapes = {};
	protected int m_iDebugToken;
	protected ref TraceParam m_SightTrace;
	protected IEntity m_SightViewer;

	protected bool m_bPlanReady;
	protected bool m_bFinished;
	protected bool m_bCancelled;
	protected bool m_bRetain;
	protected int m_iDeferPassesUsed;

	protected float m_fLastPlanningAttempt;

	protected static const float PLANNING_INTERVAL_MS = 1000.0;
	protected static const float STILL_DISTANCE = 0.1;
	protected static const float PROGRESS_DISTANCE = 0.5;
	// Suppression falls off over tens of seconds, and a remembered body keeps
	// the soldier alerted the whole time. That is long enough to miss the
	// node. A second covers a corner blocking the trace.
	protected static const float CONTACT_GRACE_MS = 1000;

	void KK_ClearBuildingActivity(
		SCR_AIGroupUtilityComponent utility,
		AIWaypoint relatedWaypoint)
	{
		m_ClearWaypoint =
			KK_ClearBuildingWaypoint.Cast(relatedWaypoint);
	
		m_Group = SCR_AIGroup.Cast(utility.GetAIAgent());
	
		if (m_Group)
		{
			m_Pathfinding = AIPathfindingComponent.Cast(
				m_Group.FindComponent(AIPathfindingComponent)
			);
		}
	
		m_Plan = new KK_BuildingInteriorPlan();
		ClaimPendingBuilding();
	
		SetPriority(
			SCR_AIActionBase.PRIORITY_LEVEL_GAMEMASTER
		);
		SetPriorityLevel(
			SCR_AIActionBase.PRIORITY_LEVEL_GAMEMASTER
		);
	}

	override void OnActionSelected()
	{
		super.OnActionSelected();
	
		// An aborted activity may remain queued until the utility
		// component finishes its current evaluation pass.
		if (
			m_bFinished ||
			m_bCancelled ||
			!m_ClearWaypoint
		)
		{
			return;
		}
	
		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Clear Building activity selected at %1",
				m_ClearWaypoint.GetOrigin()
			);

		KK_GarrisonHold.NoteOrderGroup(m_Group);
		if (m_iDebugToken == 0)
			m_iDebugToken = KK_InteriorDebugOverlay.Claim(m_Group);
		HoldSquadClearing();
	}

	// Every soldier on this squad, before a route exists. Planning can
	// take a second, and a player command is already moving them.
	protected void HoldSquadClearing()
	{
		if (!m_Group)
			return;

		array<AIAgent> agents = {};
		m_Group.GetAgents(agents);
		foreach (AIAgent agent : agents)
		{
			if (!agent)
				continue;

			IEntity body = agent.GetControlledEntity();
			if (!body)
				continue;

			KK_GarrisonHold.SetClearing(body, true);
			KK_GarrisonHold.SetClearOrder(body, true);
			KK_GarrisonHold.SetOrderBehavior(body, true);
		}
	}

	protected void ReleaseSquadClearing()
	{
		if (!m_Group)
			return;

		array<AIAgent> agents = {};
		m_Group.GetAgents(agents);
		foreach (AIAgent agent : agents)
		{
			if (!agent)
				continue;

			IEntity body = agent.GetControlledEntity();
			if (!body)
				continue;

			KK_GarrisonHold.SetClearing(body, false);
			KK_GarrisonHold.SetClearOrder(body, false);
			KK_GarrisonHold.SetOrderBehavior(body, false);
		}
	}
	
	override float CustomEvaluate()
	{
		if (
			m_bFinished ||
			m_bCancelled ||
			!m_Group ||
			!m_ClearWaypoint
		)
		{
			return 0;
		}

		if (OrderWasReplaced())
		{
			CancelClear();
			return 0;
		}

		float currentTime =
			GetGame().GetWorld().GetWorldTime();

		if (!m_bPlanReady)
		{
			// A player command is already a high-priority move, and CRX
			// turns that into a strafe as soon as someone is in sight.
			// Assignments do not exist yet, so the lock has to land here.
			HoldSquadClearing();

			if (
				currentTime - m_fLastPlanningAttempt >=
				PLANNING_INTERVAL_MS
			)
			{
				m_fLastPlanningAttempt = currentTime;
				UpdatePlanning();
			}

			return GetPriority();
		}

		MarkSeenTargets(currentTime);
		EvaluateAssignments(currentTime);

		if (m_bFinished || m_bCancelled)
			return 0;

		// Arrival can put a unit on a node in this pass. Mark what
		// that position can see before the next move turns them away.
		MarkSeenTargets(currentTime);
		KK_GarrisonHold.PollRearmReturn(
			m_mAmmoReleased,
			m_Group,
			currentTime
		);
		FillAvailableAssignments(currentTime);

		if (m_aAssignments.IsEmpty() && ReleaseDeferredTargets())
			FillAvailableAssignments(currentTime);

		if (
			m_aAssignments.IsEmpty() &&
			m_Plan.IsFinished()
		)
		{
			CompleteClear();
			return 0;
		}

		if (
			m_ClearWaypoint.GetDebugDraw() &&
			KK_InteriorDebugOverlay.Owns(m_iDebugToken)
		)
			DrawDebug();
		else
			ClearDebug();

		return GetPriority();
	}

	protected void ClaimPendingBuilding()
	{
		if (!m_Group || !m_ClearWaypoint)
			return;

		BaseBuilding building;
		bool locked;
		vector orderAim;
		bool hasOrderAim = KK_BuildingResolver.PeekOrderAim(m_Group, orderAim);
		if (!KK_BuildingResolver.TakePendingOrder(m_Group, building, locked))
			return;

		m_ClearWaypoint.SetOrderBuilding(building, locked);
		if (hasOrderAim)
			m_ClearWaypoint.SetOrderAim(orderAim);
	}

	// Planning can begin before the aimed building is stored on the waypoint.
	protected void AlignLockedBuilding()
	{
		if (!m_ClearWaypoint || m_bPlanReady)
			return;

		if (!m_ClearWaypoint.IsOrderBuildingLocked())
			return;

		BaseBuilding lockedBuilding = m_ClearWaypoint.GetOrderBuilding();
		if (
			m_aBuildingCandidates.Count() == 1 &&
			m_aBuildingCandidates[0] == lockedBuilding
		)
			return;

		m_aBuildingCandidates.Clear();
		m_Building = null;
		m_iBuildingCandidateIndex = 0;
		m_iNavmeshLoadAttempts = 0;
	}

	protected void UpdatePlanning()
	{
		AlignLockedBuilding();

		if (m_aBuildingCandidates.IsEmpty())
		{
			// The aimed piece stays on that building. A ground click can still move on.
			KK_BuildingResolver.FillOrderCandidates(
				m_aBuildingCandidates,
				m_ClearWaypoint.GetOrderBuilding(),
				m_ClearWaypoint.IsOrderBuildingLocked(),
				m_ClearWaypoint.GetOrigin(),
				m_ClearWaypoint.GetBuildingSearchRadius()
			);

			m_iBuildingCandidateIndex = 0;
		}

		if (!m_Pathfinding)
		{
			AbortClear("group has no pathfinding component");
			return;
		}

		while (!m_bPlanReady)
		{
			if (!m_Building)
			{
				if (
					m_iBuildingCandidateIndex >=
					m_aBuildingCandidates.Count()
				)
				{
					AbortClear("no nearby building with interior");
					return;
				}

				m_Building =
					m_aBuildingCandidates[m_iBuildingCandidateIndex];

				if (SCR_BaseGameMode.KK_LogEnabled())
					PrintFormat(
						"KK: Clear Building selected %1",
						m_Building
					);
			}

			if (!m_Plan.EnsureNavmeshLoaded(
				m_Pathfinding,
				m_Building
			))
			{
				m_iNavmeshLoadAttempts++;

				// One wait lets a streaming tile arrive. If it still
				// is not loaded, this structure has no usable navmesh.
				if (m_iNavmeshLoadAttempts < 2)
					return;

				if (SCR_BaseGameMode.KK_LogEnabled())
					PrintFormat(
						"KK: Navmesh not available for %1, trying next building",
						m_Building
					);

				m_Building = null;
				m_iBuildingCandidateIndex++;
				m_iNavmeshLoadAttempts = 0;
				continue;
			}

			m_iNavmeshLoadAttempts = 0;

			vector orderStart;
			bool startFromOrder = OrderStart(orderStart);

			if (m_Plan.Generate(
				m_Group,
				m_Pathfinding,
				m_Building,
				m_ClearWaypoint.GetHorizontalSpacing(),
				m_ClearWaypoint.GetVerticalSpacing(),
				m_ClearWaypoint.GetDeduplicateDistance(),
				m_ClearWaypoint.GetClusterRadius(),
				GetFilterUnreachableIslands(),
				GetFilterBuildingSurfaces(),
				false,
				orderStart,
				startFromOrder
			))
			{
				break;
			}

			if (SCR_BaseGameMode.KK_LogEnabled())
				PrintFormat(
					"KK: No interior navmesh samples in %1, trying next building",
					m_Building
				);

			m_Building = null;
			m_iBuildingCandidateIndex++;
		}

		m_bPlanReady = true;

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Clear Building plan ready with %1 targets",
				m_Plan.GetTargets().Count()
			);

		float readyTime = GetGame().GetWorld().GetWorldTime();
		MarkSeenTargets(readyTime);
		FillAvailableAssignments(readyTime);
	}

	protected void EvaluateAssignments(float currentTime)
	{
		bool passageOn = KK_Passage.Active();
		ref map<AIAgent, ref KK_PassageOrder> passageOrders;
		if (passageOn)
		{
			passageOrders = new map<AIAgent, ref KK_PassageOrder>();
			array<ref KK_PassageSoldier> passageSoldiers = {};
			CollectPassageSoldiers(passageSoldiers);
			KK_Passage.Resolve(
				passageSoldiers,
				m_Pathfinding,
				passageOrders
			);
		}

		int i = m_aAssignments.Count() - 1;

		while (i >= 0)
		{
			if (i >= m_aAssignments.Count())
			{
				i = m_aAssignments.Count() - 1;
				continue;
			}

			int countBefore = m_aAssignments.Count();
			KK_InteriorAgentAssignment assignment =
				m_aAssignments[i];
			bool releaseForAmmo = false;

			if (
				assignment &&
				assignment.m_Agent &&
				assignment.m_Agent.GetControlledEntity()
			)
			{
				if (KK_GarrisonHold.IsDown(assignment.m_Agent.GetControlledEntity()))
				{
					KK_GarrisonHold.PauseDownedCQB(assignment.m_Agent);
					assignment.m_fStartedAt = currentTime;
					assignment.m_fStillSince = currentTime;
					assignment.m_fLastTimerUpdate = currentTime;
					assignment.m_fLastOrderAt = currentTime;
					i--;
					continue;
				}

				KK_PerceptionBoost.Apply(
					assignment.m_Agent,
					m_mPerceptionFactors
				);

				KK_GarrisonHold.SetClearing(
					assignment.m_Agent.GetControlledEntity(),
					true
				);
				KK_GarrisonHold.SetClearOrder(
					assignment.m_Agent.GetControlledEntity(),
					true
				);
				SyncClearHeal(assignment, currentTime);

				if (m_Building)
				{
					KK_GarrisonHold.SetGarrisonBuilding(
						assignment.m_Agent.GetControlledEntity(),
						m_Building
					);
				}

				releaseForAmmo = KK_GarrisonHold.NeedsAmmoRelease(
					assignment.m_Agent.GetControlledEntity()
				);
			}

			if (
				!assignment ||
				!assignment.m_Agent ||
				!assignment.m_Agent.GetControlledEntity()
			)
			{
				FinishAssignment(i, false);
			}
			else if (releaseForAmmo)
			{
				ReleaseForAmmo(i);
			}
			else if (
				!assignment.m_bClearsPoint &&
				!assignment.m_bOuterStack &&
				SpareHoldExpired(assignment.m_Target)
			)
			{
				ReleaseAssignment(i);
			}
			else if (
				assignment.m_bClearsPoint &&
				assignment.m_Target.m_eState ==
					KK_EInteriorTargetState.VISITED
			)
			{
				FinishAssignment(i, true);
			}
			else if (
				assignment.m_bClearsPoint &&
				KK_AuthoredRouteHelper.IsOnFinalGoal(
					assignment.m_aRouteGoals,
					assignment.m_iRouteIndex
				) &&
				vector.Distance(
					assignment.m_Agent.GetControlledEntity().GetOrigin(),
					assignment.m_Target.m_vPosition
				) <= m_ClearWaypoint.GetArrivalRadius()
			)
			{
				FinishAssignment(i, true);
			}
			else
			{
				float timerDelta =
					currentTime - assignment.m_fLastTimerUpdate;
				if (timerDelta < 0)
					timerDelta = 0;
				assignment.m_fLastTimerUpdate = currentTime;

				if (KK_GarrisonHold.HealHolding(assignment.m_Agent))
				{
					assignment.m_fStartedAt += timerDelta;
					assignment.m_fStillSince = currentTime;
					assignment.m_bHealHeld = true;
					KK_GarrisonHold.HoldForHeal(assignment.m_Agent);
					KK_GarrisonHold.TickCustomHeal(assignment.m_Agent);
					i--;
					continue;
				}

				// The bandage ended or was dropped. The move it cancelled
				// is still the route, and it has to be said again.
				if (assignment.m_bHealHeld)
				{
					assignment.m_bHealHeld = false;
					assignment.m_bWeaponUp = false;
					assignment.m_fStillSince = currentTime;
					assignment.m_fStartedAt = currentTime;
					assignment.m_fBestDistance = vector.Distance(
						assignment.m_Agent.GetControlledEntity().GetOrigin(),
						AssignmentMoveGoal(assignment)
					);
					assignment.m_fBestPathDist = -1;
					KK_GarrisonHold.ReleaseHealHold(assignment.m_Agent);
					IssueMoveOrder(
						assignment.m_Agent,
						AssignmentMoveGoal(assignment),
						EMovementType.RUN,
						true
					);
				}

				// Alert after the body is gone is not a firefight. A living
				// target still pauses the clocks for a short grace after
				// the trace breaks. The threat bar stays up much longer
				// than that, and it must not hold the route.
				// A committed shot does. He plants and fires from where he
				// stands, then the route below starts again.
				bool contact = InContact(assignment, currentTime);
				bool resumeRoute = false;
				bool planting = HoldClearPlant(
					assignment,
					contact,
					currentTime,
					resumeRoute
				);

				// Planting cancels the run for the shot. Saying it again in this
				// pass would walk him through the burst.
				if (!planting && assignment.m_bHadContact && !contact)
				{
					assignment.m_bInsidePush = false;
					assignment.m_fStillSince = currentTime;
					assignment.m_fStartedAt = currentTime;
					assignment.m_fBestDistance = vector.Distance(
						assignment.m_Agent.GetControlledEntity().GetOrigin(),
						AssignmentMoveGoal(assignment)
					);
					assignment.m_fBestPathDist = -1;
					KK_GarrisonHold.ReleaseLatentCombat(
						assignment.m_Agent.GetControlledEntity()
					);
					IssueMoveOrder(
						assignment.m_Agent,
						AssignmentMoveGoal(assignment),
						EMovementType.RUN,
						true
					);
				}
				else if (!planting && resumeRoute)
				{
					assignment.m_fStillSince = currentTime;
					assignment.m_fStartedAt = currentTime;
					assignment.m_fBestDistance = vector.Distance(
						assignment.m_Agent.GetControlledEntity().GetOrigin(),
						AssignmentMoveGoal(assignment)
					);
					assignment.m_fBestPathDist = -1;
					IssueMoveOrder(
						assignment.m_Agent,
						AssignmentMoveGoal(assignment),
						EMovementType.RUN,
						true
					);
				}
				else if (!planting && !assignment.m_bHadContact && contact)
				{
					IssueMoveOrder(
						assignment.m_Agent,
						AssignmentMoveGoal(assignment),
						EMovementType.RUN,
						true
					);
					assignment.m_bInsidePush = KK_GarrisonHold.OwnsShot(
						assignment.m_Agent
					);
				}
				else if (
					!planting &&
					!assignment.m_bInsidePush &&
					KK_GarrisonHold.OwnsShot(assignment.m_Agent) &&
					(
						contact ||
						KK_GarrisonHold.IsAware(assignment.m_Agent)
					)
				)
				{
					// He already knew someone was in the house when he got
					// inside. A sight line is not required. The move from
					// out there sits under the threat hide, so the route
					// has to be said again.
					assignment.m_bInsidePush = true;
					IssueMoveOrder(
						assignment.m_Agent,
						AssignmentMoveGoal(assignment),
						EMovementType.RUN,
						true
					);
				}
				else if (!planting && !KK_GarrisonHold.OwnsShot(assignment.m_Agent))
					assignment.m_bInsidePush = false;

				assignment.m_bHadContact = contact;

				if (contact || planting)
				{
					assignment.m_fStillSince = currentTime;
					assignment.m_fStartedAt += timerDelta;
					assignment.m_bFacingApplied = false;
				}
				else
				{
					assignment.m_bFacingApplied = false;
				}

				// A clear keeps the rifle up. Sprint, a bash, an empty gun, a
				// reload already playing, and a frag still put it down on
				// their own. The move behavior clears the raised flag, so
				// this has to be said again whenever the rifle is down.
				IEntity weaponBody =
					assignment.m_Agent.GetControlledEntity();
				if (!KK_GarrisonHold.ClearWeaponStaysUp(weaponBody))
				{
					assignment.m_bWeaponUp = false;
				}
				else
				{
					bool down = !KK_GarrisonHold.WeaponIsRaised(weaponBody);
					KK_GarrisonHold.KeepClearWeaponRaised(weaponBody);
					if (down && !assignment.m_bWeaponUp)
						OrderWeaponRaised(assignment.m_Agent, true);
					assignment.m_bWeaponUp = true;
				}

				vector unitPosition =
					assignment.m_Agent.GetControlledEntity().GetOrigin();

				bool reloadMove = false;
				if (!planting)
				{
					reloadMove = DriveClearReload(
						assignment,
						unitPosition,
						currentTime
					);
				}

				if (assignment.m_bReloadMove && !reloadMove && !planting)
				{
					assignment.m_fLastOrderAt = currentTime;
					assignment.m_fBestDistance = vector.Distance(
						unitPosition,
						AssignmentMoveGoal(assignment)
					);
					assignment.m_fBestPathDist = -1;
					IssueMoveOrder(
						assignment.m_Agent,
						AssignmentMoveGoal(assignment)
					);
				}
				assignment.m_bReloadMove = reloadMove;

				if (!reloadMove && !planting)
				{
				vector moveGoal = AssignmentMoveGoal(assignment);
				bool onFinalGoal = KK_AuthoredRouteHelper.IsOnFinalGoal(
					assignment.m_aRouteGoals,
					assignment.m_iRouteIndex
				);

				bool advancedRoute = false;
				if (
					!onFinalGoal &&
					vector.Distance(unitPosition, moveGoal) <=
						m_ClearWaypoint.GetArrivalRadius()
				)
				{
					assignment.m_iRouteIndex++;
					assignment.m_fLastOrderAt = currentTime;
					assignment.m_fStillSince = currentTime;
					assignment.m_fStartedAt = currentTime;
					moveGoal = AssignmentMoveGoal(assignment);
					assignment.m_fBestDistance = vector.Distance(
						unitPosition,
						moveGoal
					);
					assignment.m_fBestPathDist = -1;
					onFinalGoal = KK_AuthoredRouteHelper.IsOnFinalGoal(
						assignment.m_aRouteGoals,
						assignment.m_iRouteIndex
					);
					advancedRoute = true;
					IssueMoveOrder(assignment.m_Agent, moveGoal);
				}

				float distanceToTarget = vector.Distance(
					unitPosition,
					moveGoal
				);

				KK_PassageOrder passageOrder;
				bool havePassage =
					passageOn &&
					passageOrders &&
					passageOrders.Find(assignment.m_Agent, passageOrder) &&
					passageOrder;

				bool holdingSpare =
					!assignment.m_bClearsPoint &&
					onFinalGoal &&
					distanceToTarget <= m_ClearWaypoint.GetArrivalRadius() &&
					!(havePassage && passageOrder.m_bOverride);

				if (holdingSpare)
				{
					assignment.m_fStillSince = currentTime;
					assignment.m_fStartedAt = currentTime;

					IEntity holder = assignment.m_Agent.GetControlledEntity();
					bool roomLook = KK_GarrisonHold.RoomLookHolding(holder);
					if (
						contact ||
						roomLook ||
						KK_GarrisonHold.FightingInside(holder)
					)
					{
						assignment.m_bFacingApplied = false;
					}
					else if (KK_HoldFacing.HasFacing(assignment.m_Target))
					{
						KK_HoldFacing.Apply(
							assignment.m_Agent,
							assignment.m_Target
						);
						assignment.m_bFacingApplied = true;
					}
				}
				else
				{
					assignment.m_bFacingApplied = false;
				}

				bool passageOverride =
					havePassage &&
					passageOrder &&
					passageOrder.m_bOverride;
				bool passageHoldNow =
					havePassage &&
					passageOrder &&
					passageOrder.m_bHoldTimers;
				bool passageGoalMoved =
					passageOverride &&
					assignment.m_bPassageStep &&
					vector.Distance(
						assignment.m_vPassageGoal,
						passageOrder.m_vMoveTo
					) > 0.5;
				if (assignment.m_bPassageStep != passageOverride || passageGoalMoved)
				{
					assignment.m_fBestPathDist = -1;
					if (passageOverride)
					{
						assignment.m_vPassageGoal = passageOrder.m_vMoveTo;
						assignment.m_fBestDistance = vector.Distance(
							unitPosition,
							passageOrder.m_vMoveTo
						);
					}
					else
						assignment.m_fBestDistance = distanceToTarget;
				}
				assignment.m_bPassageStep = passageOverride;

				vector progressGoal = moveGoal;
				float progressDist = distanceToTarget;
				if (passageOverride)
				{
					progressGoal = passageOrder.m_vMoveTo;
					progressDist = vector.Distance(unitPosition, progressGoal);
				}

				if (passageHoldNow && !passageOverride)
					assignment.m_fBestPathDist = -1;
				else
				{
					float pathLeft;
					float nextBest;
					bool pathProgressed;
					bool havePath = false;
					if (assignment.m_Agent)
					{
						havePath = KK_AgentMove.NotePathProgress(
							assignment.m_Agent,
							progressGoal,
							assignment.m_fBestPathDist,
							PROGRESS_DISTANCE,
							pathLeft,
							nextBest,
							pathProgressed
						);
					}

					if (havePath)
					{
						assignment.m_fBestPathDist = nextBest;
						if (progressDist < assignment.m_fBestDistance)
							assignment.m_fBestDistance = progressDist;
						if (pathProgressed)
						{
							assignment.m_fStillSince = currentTime;
							assignment.m_fStartedAt = currentTime;
						}
					}
					else if (
						progressDist + PROGRESS_DISTANCE <
						assignment.m_fBestDistance
					)
					{
						assignment.m_fBestDistance = progressDist;
						assignment.m_fStillSince = currentTime;
						assignment.m_fStartedAt = currentTime;
					}
				}

				if (
					vector.Distance(
						unitPosition,
						assignment.m_vStillPosition
					) > STILL_DISTANCE
				)
				{
					assignment.m_vStillPosition = unitPosition;
					assignment.m_fStillSince = currentTime;
				}

				bool waitingOnDoor = false;
				bool passageHold = false;

				bool passageSteering = false;
				if (havePassage)
				{
					passageHold = passageOrder.m_bHoldTimers;
					passageSteering =
						passageOrder.m_bHoldTimers ||
						passageOrder.m_bOverride;
					if (passageOrder.m_bIssueNow || advancedRoute)
					{
						EMovementType passageSpeed = EMovementType.RUN;
						if (passageOrder.m_bOverride && passageOrder.m_bWalk)
							passageSpeed = EMovementType.WALK;

						assignment.m_fLastOrderAt = currentTime;
						IssueMoveOrder(
							assignment.m_Agent,
							passageOrder.m_vMoveTo,
							passageSpeed,
							true
						);
					}
				}
				else if (!passageOn)
				{
					IEntity doorEntity = assignment.m_DoorEntity;
					waitingOnDoor = KK_DoorAssist.Handle(
						assignment.m_Agent,
						moveGoal,
						doorEntity
					);
					assignment.m_DoorEntity = doorEntity;
				}

				if (passageHold || waitingOnDoor)
				{
					assignment.m_fStillSince = currentTime;

					if (waitingOnDoor)
					{
						assignment.m_bRunSet = false;
						KK_AgentMove.SetWantedSpeed(
							assignment.m_Agent,
							EMovementType.WALK
						);
					}

					if (!contact)
						assignment.m_fStartedAt += timerDelta;
				}

				bool passageWalk =
					KK_Passage.Enabled() &&
					havePassage &&
					passageOrder.m_bOverride &&
					passageOrder.m_bWalk;
				if (passageWalk)
					assignment.m_bRunSet = false;
				else if (
					KK_Passage.Enabled() &&
					!waitingOnDoor &&
					!assignment.m_bRunSet
				)
				{
					assignment.m_bRunSet = true;
					KK_AgentMove.SetWantedSpeed(
						assignment.m_Agent,
						EMovementType.RUN
					);
				}

				float stuckMs = m_ClearWaypoint.GetStuckTimeout() * 1000.0;
				float travelMs = m_ClearWaypoint.GetMovementTimeout() * 1000.0;

				if (
					!holdingSpare &&
					!passageHold &&
					stuckMs > 0 &&
					currentTime - assignment.m_fStillSince >= stuckMs
				)
				{
					if (SCR_BaseGameMode.KK_LogEnabled())
						LogStillUnit(
							assignment,
							distanceToTarget
						);

					if (assignment.m_bClearsPoint)
						FinishAssignment(i, false);
					else
						ReleaseAssignment(i);
				}
				else if (
					!holdingSpare &&
					!passageHold &&
					travelMs > 0 &&
					currentTime - assignment.m_fStartedAt >= travelMs
				)
				{
					if (SCR_BaseGameMode.KK_LogEnabled())
						PrintFormat(
							"KK: Unit movement timed out at interior target %1",
							assignment.m_Target.m_vPosition
						);

					if (assignment.m_bClearsPoint)
						FinishAssignment(i, false);
					else
						ReleaseAssignment(i);
				}
				else if (
					!passageSteering &&
					!waitingOnDoor &&
					!holdingSpare &&
					currentTime - assignment.m_fLastOrderAt >=
						KK_AgentMove.REISSUE_INTERVAL_MS &&
					currentTime - assignment.m_fStillSince >=
						KK_AgentMove.REISSUE_INTERVAL_MS
				)
				{
					assignment.m_fLastOrderAt = currentTime;
					IssueMoveOrder(
						assignment.m_Agent,
						AssignmentMoveGoal(assignment),
						EMovementType.RUN,
						true
					);
				}
				}
			}

			if (m_aAssignments.Count() != countBefore)
			{
				i = m_aAssignments.Count() - 1;
				continue;
			}

			ApplyClearLook(assignment);
			i--;
		}
	}

	// The next uncleared node on his route. A spare already on a faced
	// post looks down that facing instead. A reload sprint keeps its own head.
	protected void ApplyClearLook(notnull KK_InteriorAgentAssignment assignment)
	{
		if (!assignment.m_Agent || !assignment.m_Target)
			return;

		IEntity body = assignment.m_Agent.GetControlledEntity();
		if (!body)
			return;

		if (
			!KK_GarrisonHold.EngagingContact(body) &&
			(
				KK_GarrisonHold.SprintBeforeReload(body) ||
				KK_GarrisonHold.IsReloadBashing(body)
			)
		)
		{
			KK_GarrisonHold.ClearPathLook(body);
			return;
		}

		// The normal attack is aiming at a man past CQB range.
		if (KK_GarrisonHold.DistantBaseFight(body))
		{
			KK_GarrisonHold.YieldLookToAttack(body);
			return;
		}

		bool spareHold =
			!assignment.m_bClearsPoint &&
			KK_AuthoredRouteHelper.IsOnFinalGoal(
				assignment.m_aRouteGoals,
				assignment.m_iRouteIndex
			) &&
			vector.Distance(body.GetOrigin(), assignment.m_Target.m_vPosition) <=
				m_ClearWaypoint.GetArrivalRadius();

		vector look;
		if (spareHold && KK_HoldFacing.HasFacing(assignment.m_Target))
			look = KK_AuthoredRouteHelper.FacingLook(
				body.GetOrigin(),
				assignment.m_Target
			);
		else
			look = KK_AuthoredRouteHelper.UnclearedLook(
				m_Plan,
				assignment.m_Target,
				assignment.m_aRouteGoals,
				assignment.m_iRouteIndex
			);

		if (look == vector.Zero)
		{
			KK_GarrisonHold.ClearPathLook(body);
			return;
		}

		look = HoldLook(body, look);

		// Line of sight. The plant already stopped his feet. The rifle
		// goes to that man until the trace breaks, then back to the route.
		vector contactAim;
		if (KK_GarrisonHold.TakeContactLook(body, contactAim))
		{
			KK_GarrisonHold.HoldPathLook(body, look);
			return;
		}

		KK_GarrisonHold.SetPathLook(body, look);
	}

	// A node he is already standing on sits under the muzzle. Keep the
	// heading he arrived on, so a threat look still cannot turn him.
	protected vector HoldLook(notnull IEntity body, vector look)
	{
		vector flat = look - body.GetOrigin();
		flat[1] = 0;
		if (flat.Length() >= 1.25)
			return look;

		vector ahead = body.GetOrigin() + body.VectorToParent(Vector(0, 0, 1)) * 8;
		ahead[1] = body.GetOrigin()[1] + KK_AuthoredRouteHelper.LOOK_HEIGHT;
		return ahead;
	}

	protected void FillAvailableAssignments(float currentTime)
	{
		if (
			m_bCancelled ||
			m_bFinished ||
			!m_bPlanReady
		)
		{
			return;
		}

		int mode = m_ClearWaypoint.GetSpareMode();
		vector anchor = SquadAnchor();

		array<int> floors = {};
		array<int> clusters = {};
		CollectSweepRooms(floors, clusters);

		int floor = SweepFloor();
		if (floor == int.MAX)
			return;

		int activeIndex = FindActiveRoom(floors, clusters, floor);

		if (
			mode == KK_EClearSpareMode.FREE_PAIRS ||
			mode == KK_EClearSpareMode.SPREAD ||
			mode == KK_EClearSpareMode.SPREAD_PAIRS ||
			activeIndex < 0
		)
		{
			ReleaseSpares();
		}
		else
		{
			array<KK_InteriorTarget> openPoints = {};
			CollectPendingInRoom(
				floors[activeIndex],
				clusters[activeIndex],
				openPoints
			);

			// A previous-room hold keeps its post, so an empty
			// clearer slot never refills on its own. Pull only
			// as many as this room still has points for, and
			// only when nobody is already free to take them.
			int roomClearers = CountClearers(
				floors[activeIndex],
				clusters[activeIndex]
			);
			array<AIAgent> idle = {};
			CollectFreeAgents(idle);
			int pull = 2 - roomClearers;

			if (pull > openPoints.Count())
				pull = openPoints.Count();

			pull = pull - idle.Count();

			if (pull > 0)
			{
				vector pullFrom = anchor;
				KK_InteriorTarget nearOpen = NearestTo(openPoints, anchor);
				if (nearOpen)
					pullFrom = nearOpen.m_vPosition;

				ReleaseSparesForClearers(
					floors[activeIndex],
					clusters[activeIndex],
					pull,
					pullFrom
				);
			}

			// Previous-room holders are spread after the lead pair
			// has taken its points. Other spare modes still
			// retarget here.
			if (mode != KK_EClearSpareMode.PREVIOUS_ROOM)
			{
				RetargetSpares(
					mode,
					activeIndex,
					floors,
					clusters,
					anchor,
					currentTime
				);
			}
		}

		// A spread still has to take men off the outer wall when a
		// point is open. Anyone the split does not take stays there.
		if (
			mode == KK_EClearSpareMode.FREE_PAIRS ||
			mode == KK_EClearSpareMode.SPREAD ||
			mode == KK_EClearSpareMode.SPREAD_PAIRS
		)
		{
			int slots = OpenClearerSlots(mode, floor, floors, clusters);
			array<AIAgent> alreadyFree = {};
			CollectFreeAgents(alreadyFree);
			int pullOuter = slots - alreadyFree.Count();

			if (pullOuter > 0)
				ReleaseSparesForClearers(floor, -1, pullOuter, anchor);
		}

		array<AIAgent> free = {};
		CollectFreeAgents(free);

		if (mode == KK_EClearSpareMode.SPREAD)
		{
			AssignSpread(free, floor, anchor, currentTime);
			HoldIdleOnOuter(currentTime);
			return;
		}

		if (mode == KK_EClearSpareMode.SPREAD_PAIRS)
		{
			AssignSpreadPairs(
				free,
				floor,
				floors,
				clusters,
				anchor,
				currentTime
			);
			HoldIdleOnOuter(currentTime);
			return;
		}

		if (mode == KK_EClearSpareMode.FREE_PAIRS)
		{
			for (int roomIndex = 0; roomIndex < clusters.Count(); roomIndex++)
			{
				if (floors[roomIndex] != floor)
					continue;

				if (!RoomNeedsClear(floors[roomIndex], clusters[roomIndex]))
					continue;

				AssignClearersToRoom(
					floors[roomIndex],
					clusters[roomIndex],
					free,
					currentTime,
					anchor
				);
			}

			HoldIdleOnOuter(currentTime);
			return;
		}

		if (activeIndex < 0)
		{
			HoldIdleOnOuter(currentTime);
			return;
		}

		AssignClearersToRoom(
			floors[activeIndex],
			clusters[activeIndex],
			free,
			currentTime,
			anchor
		);

		if (mode == KK_EClearSpareMode.PREVIOUS_ROOM)
		{
			// A small room has no second waiting point, so the
			// other man of the pair would never be sent. Hold him
			// on the doorway instead of leaving the lead alone.
			if (
				CountClearers(
					floors[activeIndex],
					clusters[activeIndex]
				) == 1
			)
			{
				PostDoorTrailer(
					activeIndex,
					floors,
					clusters,
					anchor,
					currentTime
				);
			}
			else
			{
				ReleaseDoorTrailers();
			}

			PostClearedRooms(
				activeIndex,
				floors,
				clusters,
				anchor,
				free,
				currentTime
			);
			HoldIdleOnOuter(currentTime);
			return;
		}

		KK_InteriorTarget post = FindSparePost(
			mode,
			activeIndex,
			floors,
			clusters,
			anchor
		);

		if (!post)
		{
			HoldIdleOnOuter(currentTime);
			return;
		}

		foreach (AIAgent spare : free)
		{
			if (!spare || !spare.GetControlledEntity())
				continue;

			AssignSpare(spare, StableSparePost(spare, post), currentTime);
		}

		HoldIdleOnOuter(currentTime);
	}

	protected bool HasAssignment(notnull AIAgent agent)
	{
		foreach (
			KK_InteriorAgentAssignment assignment :
			m_aAssignments
		)
		{
			if (assignment && assignment.m_Agent == agent)
				return true;
		}

		return false;
	}

	protected void CollectSweepRooms(
		notnull array<int> floors,
		notnull array<int> clusters)
	{
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (!target)
				continue;

			bool seen;

			for (int i = 0; i < clusters.Count(); i++)
			{
				if (
					floors[i] == target.m_iFloor &&
					clusters[i] == target.m_iCluster
				)
				{
					seen = true;
					break;
				}
			}

			if (seen)
				continue;

			floors.Insert(target.m_iFloor);
			clusters.Insert(target.m_iCluster);
		}
	}

	// Targets are stored in visit order. The first floor that still
	// has work is the one the sweep is on.
	protected int SweepFloor()
	{
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				(
					target.m_eState != KK_EInteriorTargetState.PENDING &&
					target.m_eState != KK_EInteriorTargetState.ACTIVE
				)
			)
			{
				continue;
			}

			return target.m_iFloor;
		}

		return int.MAX;
	}

	protected int FindActiveRoom(
		notnull array<int> floors,
		notnull array<int> clusters,
		int floor)
	{
		for (int i = 0; i < clusters.Count(); i++)
		{
			if (floors[i] != floor)
				continue;

			if (RoomNeedsClear(floors[i], clusters[i]))
				return i;
		}

		return -1;
	}

	protected bool RoomNeedsClear(int floor, int cluster)
	{
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target.m_iFloor != floor ||
				target.m_iCluster != cluster
			)
			{
				continue;
			}

			if (
				target.m_eState == KK_EInteriorTargetState.PENDING ||
				target.m_eState == KK_EInteriorTargetState.ACTIVE
			)
			{
				return true;
			}
		}

		return false;
	}

	protected bool RoomIsFinished(int floor, int cluster)
	{
		bool any;
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target.m_iFloor != floor ||
				target.m_iCluster != cluster
			)
			{
				continue;
			}

			any = true;

			if (!target.IsFinished())
				return false;
		}

		return any;
	}

	protected void CollectPendingInRoom(
		int floor,
		int cluster,
		notnull array<KK_InteriorTarget> outTargets)
	{
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target.m_iFloor != floor ||
				target.m_iCluster != cluster ||
				target.m_eState != KK_EInteriorTargetState.PENDING
			)
			{
				continue;
			}

			outTargets.Insert(target);
		}
	}

	protected KK_InteriorTarget FarthestFrom(
		notnull array<KK_InteriorTarget> targets,
		vector anchor)
	{
		KK_InteriorTarget best;
		float bestDistance = -1;

		foreach (KK_InteriorTarget target : targets)
		{
			if (!target)
				continue;

			float distance = vector.Distance(anchor, target.m_vPosition);
			if (distance <= bestDistance)
				continue;

			bestDistance = distance;
			best = target;
		}

		return best;
	}

	protected KK_InteriorTarget NearestTo(
		notnull array<KK_InteriorTarget> targets,
		vector anchor)
	{
		KK_InteriorTarget best;
		float bestDistance = float.MAX;

		foreach (KK_InteriorTarget target : targets)
		{
			if (!target)
				continue;

			float distance = vector.Distance(anchor, target.m_vPosition);
			if (distance >= bestDistance)
				continue;

			bestDistance = distance;
			best = target;
		}

		return best;
	}

	protected KK_InteriorTarget NearestOpenPoint(
		int floor,
		int cluster,
		vector anchor)
	{
		array<KK_InteriorTarget> open = {};
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target.m_iFloor != floor ||
				target.m_iCluster != cluster
			)
			{
				continue;
			}

			if (
				target.m_eState != KK_EInteriorTargetState.PENDING &&
				target.m_eState != KK_EInteriorTargetState.ACTIVE
			)
			{
				continue;
			}

			open.Insert(target);
		}

		return NearestTo(open, anchor);
	}

	protected KK_InteriorTarget NearestTargetInRoom(
		int floor,
		int cluster,
		vector anchor)
	{
		array<KK_InteriorTarget> room = {};
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target.m_iFloor != floor ||
				target.m_iCluster != cluster
			)
			{
				continue;
			}

			room.Insert(target);
		}

		return NearestTo(room, anchor);
	}

	protected int CountClearers(int floor, int cluster)
	{
		int count;

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (
				!assignment ||
				!assignment.m_bClearsPoint ||
				!assignment.m_Target ||
				assignment.m_Target.m_iFloor != floor ||
				assignment.m_Target.m_iCluster != cluster
			)
			{
				continue;
			}

			count++;
		}

		return count;
	}

	protected void AssignSpread(
		notnull array<AIAgent> free,
		int floor,
		vector anchor,
		float currentTime)
	{
		while (!free.IsEmpty())
		{
			array<KK_InteriorTarget> pending = {};
			CollectPendingOnFloor(floor, pending);

			if (pending.IsEmpty())
				return;

			array<vector> claimed = {};
			CollectAssignedTargets(floor, claimed);

			KK_InteriorTarget target = FarthestFromClaimed(
				pending,
				claimed,
				anchor
			);

			if (!target)
				return;

			AIAgent agent = TakeClosestAgent(free, target.m_vPosition);
			if (!agent)
				return;

			AssignClearer(agent, target, currentTime, "spread");
		}
	}

	protected void CollectPendingOnFloor(
		int floor,
		notnull array<KK_InteriorTarget> outTargets)
	{
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target.m_iFloor != floor ||
				target.m_eState != KK_EInteriorTargetState.PENDING
			)
			{
				continue;
			}

			outTargets.Insert(target);
		}
	}

	protected void CollectAssignedTargets(
		int floor,
		notnull array<vector> claimed)
	{
		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (
				!assignment ||
				!assignment.m_bClearsPoint ||
				!assignment.m_Target ||
				assignment.m_Target.m_iFloor != floor
			)
			{
				continue;
			}

			claimed.Insert(assignment.m_Target.m_vPosition);
		}
	}

	protected KK_InteriorTarget FarthestFromClaimed(
		notnull array<KK_InteriorTarget> pending,
		notnull array<vector> claimed,
		vector anchor)
	{
		if (claimed.IsEmpty())
			return FarthestFrom(pending, anchor);

		KK_InteriorTarget best;
		float bestSeparation = -1;

		foreach (KK_InteriorTarget target : pending)
		{
			if (!target)
				continue;

			float nearest = float.MAX;

			foreach (vector claim : claimed)
			{
				float distance = vector.Distance(claim, target.m_vPosition);
				if (distance < nearest)
					nearest = distance;
			}

			if (nearest <= bestSeparation)
				continue;

			bestSeparation = nearest;
			best = target;
		}

		return best;
	}

	protected void AssignSpreadPairs(
		notnull array<AIAgent> free,
		int floor,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector anchor,
		float currentTime)
	{
		while (!free.IsEmpty())
		{
			int cluster = FindSpreadPairRoom(
				floor,
				floors,
				clusters,
				anchor
			);

			if (cluster < 0)
				return;

			array<KK_InteriorTarget> pending = {};
			CollectPendingInRoom(floor, cluster, pending);

			if (pending.IsEmpty())
				return;

			array<vector> claimed = {};
			CollectAssignedTargets(floor, claimed);

			KK_InteriorTarget leadPoint = FarthestFromClaimed(
				pending,
				claimed,
				anchor
			);

			if (!leadPoint)
				return;

			vector roomCenter = vector.Zero;

			foreach (KK_InteriorTarget point : pending)
			{
				if (!point)
					continue;

				roomCenter += point.m_vPosition;
			}

			roomCenter = roomCenter / pending.Count();

			int openSlots = 2 - CountClearers(floor, cluster);

			string leadRole = "spread lead";
			if (openSlots < 2)
				leadRole = "spread trailer";

			AIAgent lead = TakeClosestAgent(free, roomCenter);
			if (!lead)
				return;

			AssignClearer(lead, leadPoint, currentTime, leadRole);

			if (free.IsEmpty() || openSlots < 2)
				continue;

			array<KK_InteriorTarget> others = {};

			foreach (KK_InteriorTarget point : pending)
			{
				if (!point || point == leadPoint)
					continue;

				others.Insert(point);
			}

			KK_InteriorTarget partnerPoint = FarthestFrom(
				others,
				leadPoint.m_vPosition
			);

			if (!partnerPoint)
				continue;

			AIAgent partner = TakeClosestAgent(free, roomCenter);
			if (!partner)
				return;

			AssignClearer(partner, partnerPoint, currentTime, "spread trailer");
		}
	}

	protected int FindSpreadPairRoom(
		int floor,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector anchor)
	{
		int bestCluster = -1;
		float bestSeparation = -1;

		for (int i = 0; i < clusters.Count(); i++)
		{
			if (floors[i] != floor)
				continue;

			int cluster = clusters[i];
			if (CountClearers(floor, cluster) >= 2)
				continue;

			array<KK_InteriorTarget> pending = {};
			CollectPendingInRoom(floor, cluster, pending);

			if (pending.IsEmpty())
				continue;

			array<vector> claimed = {};
			CollectAssignedTargets(floor, claimed);

			KK_InteriorTarget far = FarthestFromClaimed(
				pending,
				claimed,
				anchor
			);

			if (!far)
				continue;

			float separation = vector.Distance(anchor, far.m_vPosition);

			if (!claimed.IsEmpty())
			{
				separation = float.MAX;

				foreach (vector claim : claimed)
				{
					float distance = vector.Distance(claim, far.m_vPosition);
					if (distance < separation)
						separation = distance;
				}
			}

			if (separation <= bestSeparation)
				continue;

			bestSeparation = separation;
			bestCluster = cluster;
		}

		return bestCluster;
	}

	protected void AssignClearersToRoom(
		int floor,
		int cluster,
		notnull array<AIAgent> free,
		float currentTime,
		vector anchor)
	{
		while (CountClearers(floor, cluster) < 2)
		{
			array<KK_InteriorTarget> pending = {};
			CollectPendingInRoom(floor, cluster, pending);

			if (pending.IsEmpty())
				return;

			bool lead = CountClearers(floor, cluster) == 0;
			KK_InteriorTarget target;

			if (lead && pending.Count() > 1)
				target = FarthestFrom(pending, anchor);
			else if (!lead)
				target = NearestTo(pending, ClearerPoint(floor, cluster, anchor));
			else
				target = NearestTo(pending, anchor);

			if (!target)
				return;

			KK_InteriorTarget nearPoint = NearestTo(pending, anchor);
			AIAgent agent = TakeClosestAgent(free, nearPoint.m_vPosition);
			if (!agent)
				return;

			string role = "trailer";
			if (lead)
				role = "lead";

			AssignClearer(agent, target, currentTime, role);
		}
	}

	// The other man in the clearing pair. His point is the open
	// node nearest the lead, so he moves in beside him.
	protected vector ClearerPoint(int floor, int cluster, vector fallback)
	{
		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (
				!assignment ||
				!assignment.m_bClearsPoint ||
				!assignment.m_Target ||
				assignment.m_Target.m_iFloor != floor ||
				assignment.m_Target.m_iCluster != cluster
			)
			{
				continue;
			}

			return assignment.m_Target.m_vPosition;
		}

		return fallback;
	}

	// The pair's second man, posted on the way into the room the
	// lead is clearing. A visited doorway still counts. He stays
	// there until a second clearer exists or the lead is done.
	protected void PostDoorTrailer(
		int activeIndex,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector anchor,
		float currentTime)
	{
		int floor = floors[activeIndex];
		int cluster = clusters[activeIndex];
		KK_InteriorTarget door = DoorPoint(
			activeIndex,
			floors,
			clusters,
			anchor
		);

		if (!door)
			return;

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (!assignment || !assignment.m_bHoldsDoor)
				continue;

			if (assignment.m_Target == door)
				return;

			assignment.m_bHoldsDoor = true;
			m_mSparePost.Set(assignment.m_Agent, door);
			RetargetAssignment(assignment, door, currentTime);
			LogDoorTrailer(assignment.m_Agent, door);
			return;
		}

		array<AIAgent> idle = {};
		CollectFreeAgents(idle);
		AIAgent agent = TakeClosestAgent(idle, door.m_vPosition);

		if (!agent)
		{
			agent = ClosestSpare(door.m_vPosition);
			if (!agent)
				return;

			ReleaseSpareAgent(agent);
		}

		AssignSpare(agent, door, currentTime);

		foreach (KK_InteriorAgentAssignment created : m_aAssignments)
		{
			if (!created || created.m_Agent != agent)
				continue;

			created.m_bHoldsDoor = true;
			break;
		}

		LogDoorTrailer(agent, door);
	}

	protected KK_InteriorTarget DoorPoint(
		int activeIndex,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector anchor)
	{
		vector activeCenter = RoomCenter(
			floors[activeIndex],
			clusters[activeIndex],
			anchor
		);
		vector approach = anchor;
		array<int> cleared = {};
		CollectClearedRooms(
			activeIndex,
			floors,
			clusters,
			activeCenter,
			cleared
		);

		if (!cleared.IsEmpty())
		{
			approach = RoomCenter(
				floors[cleared[0]],
				clusters[cleared[0]],
				anchor
			);
		}

		array<KK_InteriorTarget> room = {};
		CollectTargetsInRoom(
			floors[activeIndex],
			clusters[activeIndex],
			room
		);

		KK_InteriorTarget leadTarget;
		vector leadPoint = ClearerPoint(
			floors[activeIndex],
			clusters[activeIndex],
			approach
		);

		foreach (KK_InteriorTarget target : room)
		{
			if (!target)
				continue;

			if (vector.Distance(target.m_vPosition, leadPoint) > 0.35)
				continue;

			leadTarget = target;
			break;
		}

		KK_InteriorTarget door = NearestOther(room, approach, leadTarget);
		if (door)
			return door;

		return NearestTo(room, approach);
	}

	protected KK_InteriorTarget NearestOther(
		notnull array<KK_InteriorTarget> targets,
		vector anchor,
		KK_InteriorTarget skip)
	{
		KK_InteriorTarget best;
		float bestDistance = float.MAX;

		foreach (KK_InteriorTarget target : targets)
		{
			if (!target || target == skip)
				continue;

			float distance = vector.Distance(anchor, target.m_vPosition);
			if (distance >= bestDistance)
				continue;

			bestDistance = distance;
			best = target;
		}

		return best;
	}

	protected AIAgent ClosestSpare(vector position)
	{
		AIAgent best;
		float bestDistance = float.MAX;

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (
				!assignment ||
				assignment.m_bClearsPoint ||
				assignment.m_bHoldsDoor ||
				!assignment.m_Agent ||
				!assignment.m_Agent.GetControlledEntity()
			)
			{
				continue;
			}

			float distance = vector.Distance(
				assignment.m_Agent.GetControlledEntity().GetOrigin(),
				position
			);

			if (distance >= bestDistance)
				continue;

			bestDistance = distance;
			best = assignment.m_Agent;
		}

		return best;
	}

	protected void ReleaseDoorTrailers()
	{
		for (int i = m_aAssignments.Count() - 1; i >= 0; i--)
		{
			KK_InteriorAgentAssignment assignment = m_aAssignments[i];
			if (!assignment || !assignment.m_bHoldsDoor)
				continue;

			ReleaseAssignment(i);
		}
	}

	protected void LogDoorTrailer(AIAgent agent, KK_InteriorTarget door)
	{
		if (!agent || !door || !SCR_BaseGameMode.KK_LogEnabled())
			return;

		PrintFormat(
			"KK: Unit %1 door target %2 floor=%3 cluster=%4",
			agent,
			door.m_vPosition,
			door.m_iFloor,
			door.m_iCluster
		);
	}

	// One holder per node in the closest cleared room. A full room
	// spills into the next closest cleared room. Extras are not
	// stacked on a node that already has someone.
	protected void PostClearedRooms(
		int activeIndex,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector anchor,
		notnull array<AIAgent> free,
		float currentTime)
	{
		vector activeCenter = RoomCenter(
			floors[activeIndex],
			clusters[activeIndex],
			anchor
		);
		array<int> roomOrder = {};
		CollectClearedRooms(
			activeIndex,
			floors,
			clusters,
			activeCenter,
			roomOrder
		);

		array<KK_InteriorTarget> slots = {};

		foreach (int roomIndex : roomOrder)
		{
			CollectTargetsInRoom(
				floors[roomIndex],
				clusters[roomIndex],
				slots
			);
		}

		if (slots.IsEmpty())
			return;

		array<AIAgent> idle = {};
		CollectFreeAgents(idle);
		int men = idle.Count();

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (
				!assignment ||
				assignment.m_bClearsPoint ||
				assignment.m_bHoldsDoor ||
				!assignment.m_Agent ||
				!assignment.m_Agent.GetControlledEntity()
			)
			{
				continue;
			}

			men++;
		}

		array<AIAgent> staying = {};
		array<KK_InteriorTarget> kept = {};
		int seatsLeft = men;

		foreach (int roomIndex : roomOrder)
		{
			array<KK_InteriorTarget> nodes = {};
			CollectTargetsInRoom(
				floors[roomIndex],
				clusters[roomIndex],
				nodes
			);

			int roomSeats = nodes.Count();
			if (roomSeats > seatsLeft)
				roomSeats = seatsLeft;

			seatsLeft = seatsLeft - roomSeats;
			int keptHere = 0;

			foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
			{
				if (
				!assignment ||
				assignment.m_bClearsPoint ||
				assignment.m_bHoldsDoor ||
				!assignment.m_Agent ||
				!assignment.m_Target ||
				keptHere >= roomSeats ||
					staying.Find(assignment.m_Agent) >= 0 ||
					nodes.Find(assignment.m_Target) < 0 ||
					kept.Find(assignment.m_Target) >= 0
				)
				{
					continue;
				}

				kept.Insert(assignment.m_Target);
				staying.Insert(assignment.m_Agent);
				m_mSparePost.Set(assignment.m_Agent, assignment.m_Target);
				keptHere++;
			}
		}

		array<AIAgent> pool = {};

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (
				!assignment ||
				assignment.m_bClearsPoint ||
				assignment.m_bHoldsDoor ||
				!assignment.m_Agent ||
				!assignment.m_Agent.GetControlledEntity() ||
				staying.Find(assignment.m_Agent) >= 0
			)
			{
				continue;
			}

			pool.Insert(assignment.m_Agent);
		}

		foreach (AIAgent agent : idle)
		{
			if (!agent || !agent.GetControlledEntity())
				continue;

			pool.Insert(agent);
		}

		foreach (KK_InteriorTarget slot : slots)
		{
			if (!slot || kept.Find(slot) >= 0 || pool.IsEmpty())
				continue;

			AIAgent agent = TakeClosestAgent(pool, slot.m_vPosition);
			if (!agent)
				return;

			kept.Insert(slot);
			PlaceSpare(agent, slot, currentTime);
		}

		for (int i = pool.Count() - 1; i >= 0; i--)
		{
			if (!pool[i] || AgentHoldsOuterStack(pool[i]))
				continue;

			ReleaseSpareAgent(pool[i]);
		}
	}

	protected void CollectClearedRooms(
		int activeIndex,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector activeCenter,
		notnull array<int> outRooms)
	{
		array<int> remaining = {};

		for (int i = 0; i < activeIndex; i++)
		{
			if (!RoomIsFinished(floors[i], clusters[i]))
				continue;

			remaining.Insert(i);
		}

		while (!remaining.IsEmpty())
		{
			int bestList = 0;
			float bestDistance = float.MAX;

			for (int n = 0; n < remaining.Count(); n++)
			{
				vector center = RoomCenter(
					floors[remaining[n]],
					clusters[remaining[n]],
					activeCenter
				);
				float distance = vector.Distance(center, activeCenter);

				if (distance >= bestDistance)
					continue;

				bestDistance = distance;
				bestList = n;
			}

			outRooms.Insert(remaining[bestList]);
			remaining.Remove(bestList);
		}
	}

	protected vector RoomCenter(int floor, int cluster, vector fallback)
	{
		array<KK_InteriorTarget> room = {};
		CollectTargetsInRoom(floor, cluster, room);

		if (room.IsEmpty())
			return fallback;

		vector sum = vector.Zero;

		foreach (KK_InteriorTarget target : room)
		{
			if (!target)
				continue;

			sum += target.m_vPosition;
		}

		return sum / room.Count();
	}

	protected void CollectTargetsInRoom(
		int floor,
		int cluster,
		notnull array<KK_InteriorTarget> outTargets)
	{
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target.m_iFloor != floor ||
				target.m_iCluster != cluster
			)
			{
				continue;
			}

			outTargets.Insert(target);
		}
	}

	protected void PlaceSpare(
		notnull AIAgent agent,
		notnull KK_InteriorTarget target,
		float currentTime)
	{
		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (!assignment || assignment.m_Agent != agent)
				continue;

			if (assignment.m_Target == target)
			{
				m_mSparePost.Set(agent, target);
				return;
			}

			m_mSparePost.Set(agent, target);
			RetargetAssignment(assignment, target, currentTime);
			return;
		}

		AssignSpare(agent, target, currentTime);
	}

	protected void ReleaseSpareAgent(notnull AIAgent agent)
	{
		for (int i = m_aAssignments.Count() - 1; i >= 0; i--)
		{
			KK_InteriorAgentAssignment assignment = m_aAssignments[i];
			if (!assignment || assignment.m_Agent != agent)
				continue;

			if (assignment.m_bClearsPoint)
				return;

			ReleaseAssignment(i);
			return;
		}
	}

	protected KK_InteriorTarget FindSparePost(
		int mode,
		int activeIndex,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector anchor)
	{
		if (mode == KK_EClearSpareMode.PREVIOUS_ROOM)
		{
			KK_InteriorTarget previous = FindPreviousRoomPost(
				activeIndex,
				floors,
				clusters,
				anchor
			);

			if (previous)
				return previous;
		}
		else if (mode == KK_EClearSpareMode.STAGE_NEXT)
		{
			KK_InteriorTarget next = FindStagePost(
				activeIndex,
				floors,
				clusters,
				anchor
			);

			if (next)
				return next;
		}

		return NearestOpenPoint(
			floors[activeIndex],
			clusters[activeIndex],
			anchor
		);
	}

	protected KK_InteriorTarget FindPreviousRoomPost(
		int activeIndex,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector anchor)
	{
		int previous = -1;

		for (int i = 0; i < activeIndex; i++)
		{
			if (RoomIsFinished(floors[i], clusters[i]))
				previous = i;
		}

		if (previous < 0)
			return null;

		return NearestTargetInRoom(
			floors[previous],
			clusters[previous],
			anchor
		);
	}

	protected KK_InteriorTarget FindStagePost(
		int activeIndex,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector anchor)
	{
		int floor = floors[activeIndex];

		for (int i = activeIndex + 1; i < clusters.Count(); i++)
		{
			if (floors[i] != floor)
				continue;

			array<KK_InteriorTarget> pending = {};
			CollectPendingInRoom(floors[i], clusters[i], pending);

			if (pending.IsEmpty())
				continue;

			return NearestTo(pending, anchor);
		}

		return null;
	}

	protected void RetargetSpares(
		int mode,
		int activeIndex,
		notnull array<int> floors,
		notnull array<int> clusters,
		vector anchor,
		float currentTime)
	{
		KK_InteriorTarget post = FindSparePost(
			mode,
			activeIndex,
			floors,
			clusters,
			anchor
		);

		if (!post)
		{
			ReleaseSpares();
			return;
		}

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (
				!assignment ||
				assignment.m_bClearsPoint ||
				!assignment.m_Agent ||
				!assignment.m_Agent.GetControlledEntity() ||
				KK_GarrisonHold.ClearHealOpen(assignment.m_Agent.GetControlledEntity())
			)
			{
				continue;
			}

			if (
				assignment.m_Target == post ||
				SparePostAcceptable(assignment.m_Target, post)
			)
			{
				m_mSparePost.Set(assignment.m_Agent, assignment.m_Target);
				continue;
			}

			m_mSparePost.Set(assignment.m_Agent, post);
			RetargetAssignment(assignment, post, currentTime);
		}
	}

	protected void ReleaseSpares()
	{
		for (int i = m_aAssignments.Count() - 1; i >= 0; i--)
		{
			KK_InteriorAgentAssignment assignment = m_aAssignments[i];
			if (!assignment || assignment.m_bClearsPoint || assignment.m_bOuterStack)
				continue;

			if (
				assignment.m_Agent &&
				KK_GarrisonHold.ClearHealOpen(assignment.m_Agent.GetControlledEntity())
			)
			{
				continue;
			}

			ReleaseAssignment(i);
		}
	}

	// Prefer a spare already standing in the room being cleared,
	// then the one closest to the point that still needs a man.
	protected void ReleaseSparesForClearers(
		int floor,
		int cluster,
		int needed,
		vector anchor)
	{
		while (needed > 0)
		{
			int bestIndex = -1;
			float bestDistance = float.MAX;
			bool bestInRoom = false;

			for (int i = 0; i < m_aAssignments.Count(); i++)
			{
				KK_InteriorAgentAssignment assignment = m_aAssignments[i];
				if (
					!assignment ||
					assignment.m_bClearsPoint ||
					!assignment.m_Agent ||
					!assignment.m_Agent.GetControlledEntity() ||
					KK_GarrisonHold.ClearHealOpen(assignment.m_Agent.GetControlledEntity())
				)
				{
					continue;
				}

				bool inRoom =
					assignment.m_Target &&
					assignment.m_Target.m_iFloor == floor &&
					assignment.m_Target.m_iCluster == cluster;
				float distance = vector.Distance(
					assignment.m_Agent.GetControlledEntity().GetOrigin(),
					anchor
				);

				if (
					bestIndex >= 0 &&
					bestInRoom &&
					!inRoom
				)
				{
					continue;
				}

				if (
					bestIndex >= 0 &&
					inRoom == bestInRoom &&
					distance >= bestDistance
				)
				{
					continue;
				}

				bestIndex = i;
				bestDistance = distance;
				bestInRoom = inRoom;
			}

			if (bestIndex < 0)
				return;

			ReleaseAssignment(bestIndex);
			needed--;
		}
	}

	// An open cluster keeps the bandage off. A finished one lets a
	// wounded man stop there before the next room.
	protected void SyncClearHeal(
		notnull KK_InteriorAgentAssignment assignment,
		float currentTime)
	{
		if (!assignment.m_Agent || !assignment.m_Target)
			return;

		IEntity body = assignment.m_Agent.GetControlledEntity();
		if (!body)
			return;

		if (RoomNeedsClear(assignment.m_Target.m_iFloor, assignment.m_Target.m_iCluster))
			KK_GarrisonHold.CloseClearHeal(body);
		else
			KK_GarrisonHold.OfferClearHeal(body, currentTime);
	}

	protected void CollectFreeAgents(notnull array<AIAgent> free)
	{
		array<AIAgent> agents = {};
		m_Group.GetAgents(agents);

		foreach (AIAgent agent : agents)
		{
			if (
				!agent ||
				!agent.GetControlledEntity() ||
				HasAssignment(agent) ||
				m_mAmmoReleased.Contains(agent) ||
				KK_GarrisonHold.ClearHealOpen(agent.GetControlledEntity())
			)
			{
				continue;
			}

			free.Insert(agent);
		}
	}

	protected AIAgent TakeClosestAgent(
		notnull array<AIAgent> agents,
		vector position)
	{
		int bestIndex = -1;
		float bestDistance = float.MAX;

		for (int i = 0; i < agents.Count(); i++)
		{
			AIAgent agent = agents[i];
			if (!agent || !agent.GetControlledEntity())
				continue;

			float distance = vector.Distance(
				agent.GetControlledEntity().GetOrigin(),
				position
			);

			if (distance >= bestDistance)
				continue;

			bestDistance = distance;
			bestIndex = i;
		}

		if (bestIndex < 0)
			return null;

		AIAgent chosen = agents[bestIndex];
		agents.Remove(bestIndex);
		return chosen;
	}

	protected vector AssignmentMoveGoal(
		notnull KK_InteriorAgentAssignment assignment)
	{
		if (!assignment.m_Target)
			return vector.Zero;

		return KK_AuthoredRouteHelper.CurrentMoveGoal(
			assignment.m_Target,
			assignment.m_aRouteGoals,
			assignment.m_iRouteIndex
		);
	}

	protected void AssignClearer(
		notnull AIAgent agent,
		notnull KK_InteriorTarget target,
		float currentTime,
		string role)
	{
		target.m_eState = KK_EInteriorTargetState.ACTIVE;

		vector origin = agent.GetControlledEntity().GetOrigin();
		KK_InteriorAgentAssignment assignment =
			new KK_InteriorAgentAssignment(
				agent,
				target,
				currentTime,
				origin
			);

		KK_AuthoredRouteHelper.BuildGoals(
			m_Plan,
			origin,
			target,
			assignment.m_aRouteGoals
		);
		assignment.m_iRouteIndex = 0;
		assignment.m_fBestDistance = vector.Distance(
			origin,
			AssignmentMoveGoal(assignment)
		);

		m_aAssignments.Insert(assignment);
		KK_GarrisonHold.NoteOrderSoldier(agent);
		KK_PerceptionBoost.Apply(agent, m_mPerceptionFactors);
		IssueMoveOrder(agent, AssignmentMoveGoal(assignment));

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Unit %1 %2 target %3 floor=%4 cluster=%5 attempt=%6",
				agent,
				role,
				target.m_vPosition,
				target.m_iFloor,
				target.m_iCluster,
				target.m_iRetries + 1
			);
	}

	protected void AssignSpare(
		notnull AIAgent agent,
		notnull KK_InteriorTarget target,
		float currentTime)
	{
		vector origin = agent.GetControlledEntity().GetOrigin();
		KK_InteriorAgentAssignment assignment =
			new KK_InteriorAgentAssignment(
				agent,
				target,
				currentTime,
				origin
			);

		assignment.m_bClearsPoint = false;
		KK_AuthoredRouteHelper.BuildGoals(
			m_Plan,
			origin,
			target,
			assignment.m_aRouteGoals
		);
		assignment.m_iRouteIndex = 0;
		assignment.m_fBestDistance = vector.Distance(
			origin,
			AssignmentMoveGoal(assignment)
		);

		m_aAssignments.Insert(assignment);
		KK_GarrisonHold.NoteOrderSoldier(agent);
		KK_PerceptionBoost.Apply(agent, m_mPerceptionFactors);
		IssueMoveOrder(agent, AssignmentMoveGoal(assignment));

		KK_InteriorTarget previousPost;
		bool samePost =
			m_mSparePost.Find(agent, previousPost) &&
			previousPost == target;
		m_mSparePost.Set(agent, target);

		if (!samePost && SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Unit %1 spare target %2 floor=%3 cluster=%4",
				agent,
				target.m_vPosition,
				target.m_iFloor,
				target.m_iCluster
			);
	}

	// Keep the node he already has when the newly chosen one is only the
	// other side of a wobbling squad center.
	protected KK_InteriorTarget StableSparePost(
		notnull AIAgent agent,
		KK_InteriorTarget desired)
	{
		KK_InteriorTarget held;
		if (!m_mSparePost.Find(agent, held) || !SparePostAcceptable(held, desired))
			return desired;

		return held;
	}

	// A hold on a cleared-room node stays until that room is no
	// longer where the extras belong. Any other spare loses a
	// point once it has been cleared.
	protected bool SpareHoldExpired(KK_InteriorTarget target)
	{
		if (!target)
			return true;

		if (target.m_eState == KK_EInteriorTargetState.DEFERRED)
			return true;

		if (target.m_eState == KK_EInteriorTargetState.UNREACHABLE)
			return true;

		if (!target.IsFinished())
			return false;

		return !HoldingClearedRoom();
	}

	protected bool HoldingClearedRoom()
	{
		return m_ClearWaypoint &&
			m_ClearWaypoint.GetSpareMode() ==
				KK_EClearSpareMode.PREVIOUS_ROOM;
	}

	protected bool SparePostAcceptable(
		KK_InteriorTarget held,
		KK_InteriorTarget desired)
	{
		if (!held || SpareHoldExpired(held))
			return false;

		if (!desired || held == desired)
			return true;

		if (held.m_iFloor != desired.m_iFloor)
			return false;

		if (held.m_iCluster == desired.m_iCluster)
			return true;

		// A cleared-room hold moves when that room is no longer the
		// one behind the sweep, not when the squad center wobbles
		// onto a neighboring node.
		if (HoldingClearedRoom())
			return false;

		return vector.Distance(held.m_vPosition, desired.m_vPosition) <= 6;
	}

	protected void RetargetAssignment(
		notnull KK_InteriorAgentAssignment assignment,
		notnull KK_InteriorTarget target,
		float currentTime)
	{
		vector origin =
			assignment.m_Agent.GetControlledEntity().GetOrigin();

		assignment.m_bFacingApplied = false;
		assignment.m_bOuterStack = false;
		assignment.m_Target = target;
		assignment.m_fStartedAt = currentTime;
		assignment.m_fStillSince = currentTime;
		assignment.m_fLastTimerUpdate = currentTime;
		assignment.m_fLastOrderAt = currentTime;
		assignment.m_vStillPosition = origin;
		assignment.m_fBestPathDist = -1;
		assignment.m_DoorEntity = null;
		KK_AuthoredRouteHelper.BuildGoals(
			m_Plan,
			origin,
			target,
			assignment.m_aRouteGoals
		);
		assignment.m_iRouteIndex = 0;
		assignment.m_fBestDistance = vector.Distance(
			origin,
			AssignmentMoveGoal(assignment)
		);
		IssueMoveOrder(assignment.m_Agent, AssignmentMoveGoal(assignment));

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Unit %1 spare retarget %2 floor=%3 cluster=%4",
				assignment.m_Agent,
				target.m_vPosition,
				target.m_iFloor,
				target.m_iCluster
			);
	}

	protected vector SquadAnchor()
	{
		array<AIAgent> agents = {};
		m_Group.GetAgents(agents);

		vector sum = vector.Zero;
		int count;

		foreach (AIAgent agent : agents)
		{
			if (!agent || !agent.GetControlledEntity())
				continue;

			sum += agent.GetControlledEntity().GetOrigin();
			count++;
		}

		if (count == 0)
			return m_ClearWaypoint.GetOrigin();

		return sum / count;
	}

	// The floor the sweep starts on. The outside line uses its ground.
	protected int EntryFloor()
	{
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (!target)
				continue;

			return target.m_iFloor;
		}

		return 0;
	}

	protected int OpenClearerSlots(
		int mode,
		int floor,
		notnull array<int> floors,
		notnull array<int> clusters)
	{
		if (mode == KK_EClearSpareMode.SPREAD)
		{
			array<KK_InteriorTarget> pending = {};
			CollectPendingOnFloor(floor, pending);
			return pending.Count();
		}

		if (
			mode != KK_EClearSpareMode.FREE_PAIRS &&
			mode != KK_EClearSpareMode.SPREAD_PAIRS
		)
		{
			return 0;
		}

		int slots;

		for (int i = 0; i < clusters.Count(); i++)
		{
			if (floors[i] != floor)
				continue;

			if (!RoomNeedsClear(floors[i], clusters[i]))
				continue;

			array<KK_InteriorTarget> pending = {};
			CollectPendingInRoom(floors[i], clusters[i], pending);

			int cap = 2;
			if (pending.Count() < cap)
				cap = pending.Count();

			int have = CountClearers(floors[i], clusters[i]);
			if (have >= cap)
				continue;

			slots += cap - have;
		}

		return slots;
	}

	// Men the split has not sent in. They line up outside the near
	// wall. An interior hold would walk them in with the entry pair.
	protected void HoldIdleOnOuter(float currentTime)
	{
		if (!m_Plan || !m_Building)
			return;

		array<AIAgent> free = {};
		CollectFreeAgents(free);

		int waiting = free.Count();

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (!assignment || !assignment.m_bOuterStack || assignment.m_bHoldsDoor)
				continue;

			waiting++;
		}

		if (waiting <= 0)
			return;

		if (!EnsureOuterSlots(waiting))
			return;

		array<KK_InteriorTarget> taken = {};

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (
				!assignment ||
				!assignment.m_bOuterStack ||
				assignment.m_bHoldsDoor ||
				!assignment.m_Target
			)
			{
				continue;
			}

			if (m_aOuterSlots.Find(assignment.m_Target) >= 0)
			{
				taken.Insert(assignment.m_Target);
				continue;
			}

			KK_InteriorTarget slot = TakeOuterSlot(taken, assignment.m_Agent);
			if (!slot)
				continue;

			taken.Insert(slot);
			MoveToOuter(assignment, slot, currentTime);
		}

		foreach (AIAgent spare : free)
		{
			if (!spare || !spare.GetControlledEntity())
				continue;

			KK_InteriorTarget slot = TakeOuterSlot(taken, spare);
			if (!slot)
				return;

			taken.Insert(slot);
			AssignOuterStack(spare, slot, currentTime);
		}
	}

	protected bool EnsureOuterSlots(int count)
	{
		if (!EnsureOuterBasis())
			return false;

		while (m_aOuterSlots.Count() < count)
		{
			int index = m_aOuterSlots.Count();
			vector position = m_vOuterCenter + OuterSlotShift(index);

			vector snapped;
			if (!SnapOutside(position, snapped))
				snapped = position;

			vector local = m_Building.CoordToLocal(snapped);
			KK_InteriorTarget slot = new KK_InteriorTarget(snapped, local, EntryFloor());
			slot.m_eState = KK_EInteriorTargetState.VISITED;
			slot.m_iCluster = -1;
			vector inward;
			inward[0] = -m_vOuterOutward[0];
			inward[1] = 0;
			inward[2] = -m_vOuterOutward[2];
			slot.m_vFacing = inward;
			m_aOuterSlots.Insert(slot);
		}

		return !m_aOuterSlots.IsEmpty();
	}

	// The squad's first position picks the wall. Later movement must
	// not swing the line around to another face.
	protected bool EnsureOuterBasis()
	{
		if (m_bOuterBasisReady)
			return true;

		if (!m_Building)
			return false;

		if (!m_bOuterApproachSet)
		{
			m_vOuterApproach = SquadAnchor();
			m_bOuterApproachSet = true;
		}

		vector mins;
		vector maxs;
		m_Building.GetBounds(mins, maxs);

		vector centerLocal;
		centerLocal[0] = (mins[0] + maxs[0]) * 0.5;
		centerLocal[1] = mins[1];
		centerLocal[2] = (mins[2] + maxs[2]) * 0.5;

		vector approachLocal = m_Building.CoordToLocal(m_vOuterApproach);
		vector dir;
		dir[0] = approachLocal[0] - centerLocal[0];
		dir[1] = 0;
		dir[2] = approachLocal[2] - centerLocal[2];

		if (dir.Length() < 0.05)
			dir = Vector(0, 0, 1);

		float tx = float.MAX;
		float tz = float.MAX;

		if (Math.AbsFloat(dir[0]) > 0.001)
		{
			float plane = maxs[0];
			if (dir[0] < 0)
				plane = mins[0];

			tx = (plane - centerLocal[0]) / dir[0];
		}

		if (Math.AbsFloat(dir[2]) > 0.001)
		{
			float plane = maxs[2];
			if (dir[2] < 0)
				plane = mins[2];

			tz = (plane - centerLocal[2]) / dir[2];
		}

		float scale = tx;
		if (tz < scale)
			scale = tz;

		if (scale <= 0)
			scale = 1;

		vector hit = centerLocal + dir * scale;
		dir.Normalize();

		const float WALL_GAP = 1.75;
		vector outsideLocal = hit + dir * WALL_GAP;
		outsideLocal[1] = centerLocal[1];

		vector outwardWorld =
			m_Building.CoordToParent(centerLocal + dir) -
			m_Building.CoordToParent(centerLocal);
		outwardWorld[1] = 0;

		if (outwardWorld.Length() < 0.01)
			return false;

		outwardWorld.Normalize();

		vector alongWorld = Vector(-outwardWorld[2], 0, outwardWorld[0]);
		vector outsideWorld = m_Building.CoordToParent(outsideLocal);
		outsideWorld[1] = OuterGround(m_vOuterApproach[1]);
		m_vOuterOutward = outwardWorld;

		vector snapped;
		if (!SnapOutside(outsideWorld, snapped))
			snapped = outsideWorld;

		m_vOuterCenter = snapped;
		m_vOuterAlong = alongWorld;
		m_bOuterBasisReady = true;
		return true;
	}

	protected float OuterGround(float fallback)
	{
		int floor = EntryFloor();
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (!target || target.m_iFloor != floor)
				continue;

			return target.m_vPosition[1];
		}

		return fallback;
	}

	protected vector OuterSlotShift(int index)
	{
		if (index <= 0)
			return vector.Zero;

		const float SPACING = 1.25;
		int step = (index + 1) / 2;
		float sign = 1;
		if (index % 2 == 0)
			sign = -1;

		return m_vOuterAlong * (sign * step * SPACING);
	}

	protected bool SnapOutside(vector position, out vector snapped)
	{
		snapped = position;

		if (!m_Pathfinding)
			return false;

		NavmeshWorldComponent navmesh = m_Pathfinding.GetNavmeshComponent();
		if (!navmesh)
			return false;

		for (int step = 0; step < 5; step++)
		{
			vector query = position + m_vOuterOutward * (step * 0.8);
			vector reachable;

			if (!navmesh.GetReachablePoint(query, 2.0, reachable))
				continue;

			if (PointInsideFootprint(reachable))
				continue;

			snapped = reachable;
			return true;
		}

		return false;
	}

	protected bool PointInsideFootprint(vector worldPosition)
	{
		if (!m_Building)
			return false;

		vector mins;
		vector maxs;
		m_Building.GetBounds(mins, maxs);
		vector local = m_Building.CoordToLocal(worldPosition);

		return local[0] > mins[0] + 0.2 &&
			local[0] < maxs[0] - 0.2 &&
			local[2] > mins[2] + 0.2 &&
			local[2] < maxs[2] - 0.2;
	}

	protected KK_InteriorTarget TakeOuterSlot(
		notnull array<KK_InteriorTarget> taken,
		notnull AIAgent agent)
	{
		KK_InteriorTarget best;
		float bestDistance = float.MAX;
		vector origin = agent.GetControlledEntity().GetOrigin();

		foreach (KK_InteriorTarget slot : m_aOuterSlots)
		{
			if (!slot || taken.Find(slot) >= 0)
				continue;

			float distance = vector.Distance(origin, slot.m_vPosition);
			if (distance >= bestDistance)
				continue;

			bestDistance = distance;
			best = slot;
		}

		return best;
	}

	protected void AssignOuterStack(
		notnull AIAgent agent,
		notnull KK_InteriorTarget target,
		float currentTime)
	{
		vector origin = agent.GetControlledEntity().GetOrigin();
		KK_InteriorAgentAssignment assignment =
			new KK_InteriorAgentAssignment(
				agent,
				target,
				currentTime,
				origin
			);

		assignment.m_bClearsPoint = false;
		assignment.m_bOuterStack = true;
		assignment.m_aRouteGoals.Clear();
		assignment.m_iRouteIndex = 0;

		m_aAssignments.Insert(assignment);
		m_mSparePost.Set(agent, target);
		KK_GarrisonHold.NoteOrderSoldier(agent);
		KK_PerceptionBoost.Apply(agent, m_mPerceptionFactors);
		IssueMoveOrder(agent, target.m_vPosition);

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Unit %1 outer stack %2",
				agent,
				target.m_vPosition
			);
	}

	protected void MoveToOuter(
		notnull KK_InteriorAgentAssignment assignment,
		notnull KK_InteriorTarget target,
		float currentTime)
	{
		vector origin = assignment.m_Agent.GetControlledEntity().GetOrigin();

		assignment.m_bFacingApplied = false;
		assignment.m_bOuterStack = true;
		assignment.m_bClearsPoint = false;
		assignment.m_Target = target;
		assignment.m_fStartedAt = currentTime;
		assignment.m_fStillSince = currentTime;
		assignment.m_fLastTimerUpdate = currentTime;
		assignment.m_fLastOrderAt = currentTime;
		assignment.m_vStillPosition = origin;
		assignment.m_fBestDistance = vector.Distance(origin, target.m_vPosition);
		assignment.m_fBestPathDist = -1;
		assignment.m_DoorEntity = null;
		assignment.m_aRouteGoals.Clear();
		assignment.m_iRouteIndex = 0;
		m_mSparePost.Set(assignment.m_Agent, target);
		IssueMoveOrder(assignment.m_Agent, target.m_vPosition);
	}

	protected void SetOuterStack(notnull AIAgent agent, bool outer)
	{
		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (!assignment || assignment.m_Agent != agent)
				continue;

			assignment.m_bOuterStack = outer;
			return;
		}
	}

	protected bool AgentHoldsOuterStack(AIAgent agent)
	{
		if (!agent)
			return false;

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (!assignment || assignment.m_Agent != agent)
				continue;

			return assignment.m_bOuterStack;
		}

		return false;
	}

	protected void CollectPassageSoldiers(
		notnull array<ref KK_PassageSoldier> soldiers)
	{
		float arrival = m_ClearWaypoint.GetArrivalRadius();

		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (
				!assignment ||
				!assignment.m_Agent ||
				!assignment.m_Target ||
				!assignment.m_Agent.GetControlledEntity()
			)
			{
				continue;
			}

			if (
				!assignment.m_bClearsPoint &&
				(
					assignment.m_Target.IsFinished() ||
					assignment.m_Target.m_eState ==
						KK_EInteriorTargetState.DEFERRED
				)
			)
			{
				continue;
			}

			if (
				assignment.m_bClearsPoint &&
				assignment.m_Target.m_eState ==
					KK_EInteriorTargetState.VISITED
			)
			{
				continue;
			}

			vector origin =
				assignment.m_Agent.GetControlledEntity().GetOrigin();
			vector moveGoal = AssignmentMoveGoal(assignment);
			float distance = vector.Distance(origin, moveGoal);

			if (
				assignment.m_bClearsPoint &&
				KK_AuthoredRouteHelper.IsOnFinalGoal(
					assignment.m_aRouteGoals,
					assignment.m_iRouteIndex
				) &&
				distance <= arrival
			)
			{
				continue;
			}

			bool settled =
				!assignment.m_bClearsPoint &&
				KK_AuthoredRouteHelper.IsOnFinalGoal(
					assignment.m_aRouteGoals,
					assignment.m_iRouteIndex
				) &&
				distance <= arrival;

			soldiers.Insert(
				new KK_PassageSoldier(
					assignment.m_Agent,
					moveGoal,
					settled
				)
			);
		}
	}

	protected bool IssueReloadBash(
		notnull KK_InteriorAgentAssignment assignment,
		notnull IEntity body,
		float currentTime)
	{
		vector bashGoal;
		EMovementType bashSpeed;
		if (!KK_GarrisonHold.DriveReloadBash(
			assignment.m_Agent,
			body,
			bashGoal,
			bashSpeed
		))
		{
			return false;
		}

		KK_GarrisonHold.LogReload(body, "bash");
		KK_GarrisonHold.SetPinned(body, false);
		KK_GarrisonHold.SetReloadCover(body, false);

		bool newGoal = vector.Distance(assignment.m_vReloadGoal, bashGoal) > 0.4;
		if (
			!assignment.m_bReloadMove ||
			newGoal ||
			currentTime - assignment.m_fLastOrderAt >= 400
		)
		{
			assignment.m_vReloadGoal = bashGoal;
			assignment.m_fLastOrderAt = currentTime;
			KK_AgentMove.Issue(
				this,
				m_Group,
				assignment.m_Agent,
				bashGoal,
				m_mSoloHandlers,
				KK_AgentMove.EnterBuildingPriorityLevel(),
				bashSpeed
			);
		}
		else
		{
			KK_AgentMove.SetWantedSpeed(assignment.m_Agent, bashSpeed);
		}

		return true;
	}

	protected bool DriveClearReload(
		notnull KK_InteriorAgentAssignment assignment,
		vector unitPosition,
		float currentTime)
	{
		IEntity body = assignment.m_Agent.GetControlledEntity();
		if (!body)
			return false;

		if (IssueReloadBash(assignment, body, currentTime))
			return true;

		bool dash = KK_GarrisonHold.MustDashToReload(body);
		if (!dash)
			KK_GarrisonHold.LogReload(body, KK_GarrisonHold.ReloadSkipReason(body));
		else if (KK_GarrisonHold.SprintNodeStuck(body))
		{
			KK_GarrisonHold.LogReload(body, "node");
			KK_GarrisonHold.ClearReloadDash(body);
			KK_GarrisonHold.SetReloadCover(body, true);
			dash = false;
		}
		else if (
			KK_GarrisonHold.ReloadDashExpired(body) &&
			!KK_GarrisonHold.SprintBeforeReload(body)
		)
		{
			KK_GarrisonHold.LogReload(body, "dash-timeout");
			KK_GarrisonHold.ClearReloadDash(body);
			KK_GarrisonHold.SetReloadCover(body, true);
			dash = false;
		}

		if (dash)
		{
			vector goal;
			array<ref KK_InteriorTarget> targets;
			if (m_Plan)
				targets = m_Plan.GetTargets();

			if (!KK_GarrisonHold.KeepReloadMove(
				body,
				targets,
				unitPosition,
				goal
			))
			{
				KK_GarrisonHold.LogReload(body, "hold");
				KK_GarrisonHold.ClearReloadDash(body);
				KK_GarrisonHold.SetReloadCover(body, true);
			}
			else
			{
				EMovementType speed = KK_GarrisonHold.ReloadMoveSpeed(body);
				string choice = "break";
				if (KK_GarrisonHold.SprintBeforeReload(body))
				{
					choice = "sprint";
					KK_GarrisonHold.LowerForReloadSprint(assignment.m_Agent);
				}

				KK_GarrisonHold.LogReload(body, choice);
				KK_GarrisonHold.SetReloadCover(body, false);
				KK_GarrisonHold.SetPinned(body, false);
				assignment.m_fStillSince = currentTime;
				assignment.m_fStartedAt = currentTime;

				IEntity doorEntity = assignment.m_DoorEntity;
				bool waitingOnDoor = KK_DoorAssist.Handle(
					assignment.m_Agent,
					goal,
					doorEntity
				);
				assignment.m_DoorEntity = doorEntity;
				if (waitingOnDoor)
				{
					KK_AgentMove.SetWantedSpeed(
						assignment.m_Agent,
						EMovementType.WALK
					);
				}

				bool newGoal =
					vector.Distance(assignment.m_vReloadGoal, goal) > 1;
				if (
					!waitingOnDoor &&
					(
						!assignment.m_bReloadMove ||
						newGoal ||
						KK_GarrisonHold.ReloadOrderDue(
							body,
							currentTime - assignment.m_fLastOrderAt
						)
					)
				)
				{
					assignment.m_vReloadGoal = goal;
					assignment.m_fLastOrderAt = currentTime;
					KK_AgentMove.Issue(
						this,
						m_Group,
						assignment.m_Agent,
						goal,
						m_mSoloHandlers,
						KK_GarrisonHold.ReloadMovePriority(body),
						speed
					);
				}
				else if (!waitingOnDoor)
				{
					KK_AgentMove.SetWantedSpeed(
						assignment.m_Agent,
						speed
					);
				}

				return true;
			}
		}

		if (KK_GarrisonHold.ShouldHoldToReload(body, true))
		{
			KK_GarrisonHold.ClearReloadDash(body);
			KK_GarrisonHold.SetPinned(body, true);
			KK_GarrisonHold.ConsiderTopOff(body);
			assignment.m_fStillSince = currentTime;
			assignment.m_fStartedAt = currentTime;
			return true;
		}

		if (assignment.m_bReloadMove)
		{
			KK_GarrisonHold.ClearReloadDash(body);
			KK_GarrisonHold.SetReloadCover(body, false);
			KK_GarrisonHold.SetPinned(body, false);
		}

		return false;
	}

	// The room gun has a body it can shoot, standing or downed. Stop the
	// route and fire from this spot until that sight line breaks or the
	// body is dead. Threat with nobody in sight does not plant.
	protected bool HoldClearPlant(
		notnull KK_InteriorAgentAssignment assignment,
		bool contact,
		float currentTime,
		out bool resumeRoute)
	{
		resumeRoute = false;

		IEntity body = assignment.m_Agent.GetControlledEntity();
		if (!body)
			return false;

		if (KK_GarrisonHold.CannotShoot(body))
		{
			resumeRoute = EndClearPlant(assignment, !contact);
			return false;
		}

		// A living enemy, or a downed one still in sight. The trace going
		// false is the sight line breaking.
		bool seeing = HasLivingTarget(assignment.m_Agent);
		if (seeing)
		{
			BaseTarget held = CurrentTarget(assignment.m_Agent);
			IEntity heldEnemy = null;
			if (held)
				heldEnemy = held.GetTargetEntity();

			if (heldEnemy && KK_GarrisonHold.PastOrderContact(body, heldEnemy))
				seeing = false;
		}

		if (!seeing && KK_GarrisonHold.OrderContactSeen(body))
			seeing = true;

		// A reload sprint lowers the rifle and clears the shot. He can still
		// shoot, and someone is in sight right now, so the sprint is over.
		if (seeing && KK_GarrisonHold.SprintBeforeReload(body))
		{
			KK_GarrisonHold.ClearReloadDash(body);
			KK_GarrisonHold.SetReloadCover(body, false);
		}

		bool hold = seeing || KK_GarrisonHold.WantsSteadyShot(body);
		// A stretch with none of his damage on the man means this spot
		// is not hitting. After the try, the route has to move him.
		if (hold && KK_GarrisonHold.BarrelWantsMove(body))
			hold = false;

		if (!hold)
		{
			resumeRoute = EndClearPlant(assignment, !contact);
			return false;
		}

		if (!assignment.m_bPlanted)
		{
			assignment.m_bPlanted = true;
			assignment.m_fPlantUntil = 0;
			assignment.m_bReloadMove = false;
			assignment.m_bRunSet = false;
			if (KK_GarrisonHold.OwnsShot(assignment.m_Agent))
				assignment.m_bInsidePush = true;

			KK_GarrisonHold.ClearReloadDash(body);
			KK_GarrisonHold.SetReloadCover(body, false);
			CancelAgentOrder(assignment.m_Agent);

			if (SCR_BaseGameMode.KK_LogEnabled())
				Print("KK: Clear plant, shooting in place");
		}

		KK_GarrisonHold.SetPinned(body, true);
		KK_AgentMove.SetWantedSpeed(assignment.m_Agent, EMovementType.IDLE);
		return true;
	}

	// Drops the plant. The route starts again on the next order.
	protected bool EndClearPlant(
		notnull KK_InteriorAgentAssignment assignment,
		bool contactEnded)
	{
		bool wasPlanted = assignment.m_bPlanted;
		assignment.m_bPlanted = false;
		if (contactEnded)
			assignment.m_fPlantUntil = 0;

		if (!wasPlanted)
			return false;

		assignment.m_bRunSet = false;
		KK_GarrisonHold.SetPinned(
			assignment.m_Agent.GetControlledEntity(),
			false
		);

		if (SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: Clear plant released");

		return true;
	}

	protected void DropPlant(KK_InteriorAgentAssignment assignment)
	{
		if (!assignment)
			return;

		assignment.m_bPlanted = false;
		assignment.m_fPlantUntil = 0;
		if (!assignment.m_Agent)
			return;

		KK_GarrisonHold.SetPinned(
			assignment.m_Agent.GetControlledEntity(),
			false
		);
	}

	// The move goal is already set. This records which behavior owns the
	// body once he has failed to leave for it.
	protected void LogStillUnit(
		notnull KK_InteriorAgentAssignment assignment,
		float distanceToTarget)
	{
		string behavior = "none";
		string formationLeader = "no";
		int handlerId = -1;
		int displacement = -1;

		SCR_ChimeraAIAgent chimera =
			SCR_ChimeraAIAgent.Cast(assignment.m_Agent);
		if (chimera && chimera.m_UtilityComponent)
		{
			SCR_AIBehaviorBase current =
				chimera.m_UtilityComponent.m_CurrentBehavior;
			if (current)
				behavior = current.ClassName();

			if (chimera.m_UtilityComponent.IsSubformationLeader())
				formationLeader = "yes";
		}

		if (m_Group && assignment.m_Agent)
		{
			AIGroupMovementComponent movement =
				AIGroupMovementComponent.Cast(
					m_Group.FindComponent(AIGroupMovementComponent)
				);
			if (movement)
			{
				handlerId = movement.GetAgentMoveHandlerId(
					assignment.m_Agent
				);
				if (handlerId >= 0)
					displacement = movement.GetFormationDisplacement(
						handlerId
					);
			}
		}

		PrintFormat(
			"KK: Unit stood still for %1s, %2m from the goal, behavior %3, formation leader %4, handler %5 displacement %6",
			m_ClearWaypoint.GetStuckTimeout(),
			distanceToTarget,
			behavior,
			formationLeader,
			handlerId,
			displacement
		);
	}

	protected void IssueMoveOrder(
		notnull AIAgent agent,
		vector position,
		EMovementType movementType = EMovementType.RUN,
		bool force = false)
	{
		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();

		vector previousGoal;
		float previousAt;
		bool sameGoal =
			m_mLastMoveGoal.Find(agent, previousGoal) &&
			vector.Distance(previousGoal, position) < 0.75;
		bool recent =
			m_mLastMoveAt.Find(agent, previousAt) &&
			now - previousAt < KK_AgentMove.REISSUE_INTERVAL_MS;

		// Rebuilding the spare every pass was broadcasting a new path to the
		// same point and the soldier stuttered instead of walking it.
		if (KK_AgentMove.CrossingObstacle(agent))
			return;

		if (!force && sameGoal && recent)
		{
			KK_AgentMove.SetWantedSpeed(agent, movementType);
			return;
		}

		m_mLastMoveGoal.Set(agent, position);
		m_mLastMoveAt.Set(agent, now);

		float priority = KK_AgentMove.PRIORITY_LEVEL;
		// Attack stays selected on an unconscious body and outranks the
		// route order. With room combat on, leftover danger does the same
		// while the threat bar is still falling. Room combat off leaves
		// that fight at the normal priorities.
		// Within range of the building, threat with nobody in sight still
		// keeps this route. HoldClearPlant is what stops him once the room
		// gun has a body it can shoot. The threat hide does not.
		bool stepOver =
			HoldsDownedTarget(agent) ||
			(
				KK_GarrisonHold.UseRoomCombat() &&
				(
					!AgentInContact(agent, now) ||
					KK_GarrisonHold.OwnsShot(agent)
				)
			);
		if (stepOver)
			priority = KK_AgentMove.EnterBuildingPriorityLevel();

		KK_AgentMove.Issue(
			this,
			m_Group,
			agent,
			position,
			m_mSoloHandlers,
			priority,
			movementType
		);

		// Sprint, bash, an empty gun, a playing reload, and a frag have
		// their own lower. A raise from this order would cancel it.
		// Sending the raise again, on a rifle that is already coming up,
		// restarts that animation and the step stops.
		IEntity body = agent.GetControlledEntity();
		if (!KK_GarrisonHold.ClearWeaponStaysUp(body))
			return;

		if (!KK_GarrisonHold.RequestClearRaise(body))
			return;

		OrderWeaponRaised(agent, true);
	}

	protected void SetWeaponRaised(notnull AIAgent agent, bool raised)
	{
		IEntity controlledEntity = agent.GetControlledEntity();
		if (!controlledEntity)
			return;

		// Raising a frag restarts the throw. Room combat wants the rifle.
		if (
			KK_GarrisonHold.CombatOwnsWeapon(controlledEntity) &&
			KK_GarrisonHold.HoldingThrowable(controlledEntity)
		)
		{
			KK_GarrisonHold.ReturnToPrimary(controlledEntity);
			return;
		}

		SCR_CharacterControllerComponent controller =
			SCR_CharacterControllerComponent.Cast(
				controlledEntity.FindComponent(
					SCR_CharacterControllerComponent
				)
			);

		if (!controller)
			return;

		// A raise or lower from the move order restarts a reload already playing.
		if (KK_GarrisonHold.IsQuietReload(controlledEntity))
			return;

		if (controller.IsWeaponRaised() != raised)
			controller.SetWeaponRaised(raised);

		if (raised && controller.IsPartiallyLowered())
			controller.SetPartialLower(false);
	}

	protected void OrderWeaponRaised(notnull AIAgent agent, bool raised)
	{
		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(agent);
		if (!soldier || !soldier.m_UtilityComponent)
			return;

		SCR_AIOrder_WeaponRaised order = new SCR_AIOrder_WeaponRaised();
		order.m_bWeaponRaised = raised;
		order.SetReceiver(agent);

		soldier.m_UtilityComponent.m_Mailbox.RequestBroadcast(
			order,
			agent
		);
	}

	protected void LowerWeapons()
	{
		if (!m_Group)
			return;

		array<AIAgent> agents = {};
		m_Group.GetAgents(agents);

		foreach (AIAgent agent : agents)
		{
			if (!agent)
				continue;

			SetWeaponRaised(agent, false);
			OrderWeaponRaised(agent, false);
		}
	}

	protected bool InContact(
		notnull KK_InteriorAgentAssignment assignment,
		float currentTime)
	{
		if (!assignment.m_Agent)
			return false;

		if (HasLivingTarget(assignment.m_Agent))
		{
			assignment.m_fContactSeenAt = currentTime;
			return true;
		}

		if (!HasFightableTarget(assignment.m_Agent))
			return false;

		if (assignment.m_fContactSeenAt <= 0)
			return false;

		return currentTime - assignment.m_fContactSeenAt <= CONTACT_GRACE_MS;
	}

	protected bool AgentInContact(notnull AIAgent agent, float currentTime)
	{
		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (assignment && assignment.m_Agent == agent)
				return InContact(assignment, currentTime);
		}

		return false;
	}

	protected bool HasFightableTarget(notnull AIAgent agent)
	{
		BaseTarget target = CurrentTarget(agent);
		if (!target)
			return false;

		return KK_GarrisonHold.IsFightable(target.GetTargetEntity());
	}

	protected BaseTarget CurrentTarget(notnull AIAgent agent)
	{
		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(agent);
		if (!soldier || !soldier.m_UtilityComponent)
			return null;

		SCR_AICombatComponent combat =
			soldier.m_UtilityComponent.m_CombatComponent;

		if (!combat)
			return null;

		return combat.GetCurrentTarget();
	}

	// The selected enemy is still up and can be seen from here.
	protected bool HasLivingTarget(notnull AIAgent agent)
	{
		BaseTarget target = CurrentTarget(agent);
		if (!target)
			return false;

		IEntity enemy = target.GetTargetEntity();
		if (!enemy || !KK_GarrisonHold.IsFightable(enemy))
			return false;

		return KK_GarrisonHold.SeesTarget(
			agent.GetControlledEntity(),
			target
		);
	}

	// Attack is still holding a body that is dead or down.
	protected bool HoldsDownedTarget(notnull AIAgent agent)
	{
		BaseTarget target = CurrentTarget(agent);
		if (!target)
			return false;

		IEntity enemy = target.GetTargetEntity();
		if (!enemy)
			return false;

		return !KK_GarrisonHold.IsFightable(enemy);
	}

	protected void CancelAgentOrder(notnull AIAgent agent)
	{
		SCR_AIMessage_Cancel message =
			SCR_AIMessage_Cancel.Create(this);

		message.SetReceiver(agent);

		m_Utility.m_Mailbox.RequestBroadcast(
			message,
			agent
		);
	}

	protected override void SendCancelMessagesToAllAgents()
	{
		if (m_Group)
		{
			array<AIAgent> agents = {};
			m_Group.GetAgents(agents);

			foreach (AIAgent agent : agents)
			{
				if (!agent)
					continue;

				CancelAgentOrder(agent);
				KK_GarrisonHold.ReleaseFollowLocks(agent);
			}
		}

		KK_AgentMove.ReleaseHandlers(m_Group, m_mSoloHandlers);
	}

	protected void MarkSeenTargets(float currentTime)
	{
		if (!m_Plan || !m_Group)
			return;

		array<AIAgent> agents = {};
		m_Group.GetAgents(agents);
		float sightRetryMs = SightRetryMs();

		array<ref KK_InteriorTarget> targets =
			m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target.m_eState == KK_EInteriorTargetState.VISITED
			)
			{
				continue;
			}

			if (!IsTargetVisibleToSquad(target, agents, currentTime, sightRetryMs))
				continue;

			if (
				!StopWhenSeen() &&
				target.m_eState == KK_EInteriorTargetState.ACTIVE
			)
			{
				continue;
			}

			target.m_eState =
				KK_EInteriorTargetState.VISITED;

			if (SCR_BaseGameMode.KK_LogEnabled())
				PrintFormat(
					"KK: Interior target seen %1",
					target.m_vPosition
				);
		}
	}

	protected float SightRetryMs()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 250;

		return mode.KK_GetSightRetry() * 1000.0;
	}

	protected bool IsTargetVisibleToSquad(
		notnull KK_InteriorTarget target,
		array<AIAgent> agents,
		float currentTime,
		float sightRetryMs)
	{
		foreach (AIAgent agent : agents)
		{
			if (!agent)
				continue;

			IEntity controlledEntity =
				agent.GetControlledEntity();

			if (!controlledEntity)
				continue;

			// A man stacked on the outer side is waiting. Standing
			// there, or looking in, does not clear the node.
			if (AgentHoldsOuterStack(agent))
				continue;

			float distance = vector.Distance(
				controlledEntity.GetOrigin(),
				target.m_vPosition
			);

			if (distance <= m_ClearWaypoint.GetArrivalRadius())
				return true;

			if (distance > GetSightVisitRange())
				continue;

			if (HasLineOfSight(agent, controlledEntity, target, currentTime, sightRetryMs))
				return true;
		}

		return false;
	}

	protected bool HasLineOfSight(
		notnull AIAgent agent,
		notnull IEntity viewer,
		notnull KK_InteriorTarget target,
		float currentTime,
		float sightRetryMs)
	{
		BaseWorld world = GetGame().GetWorld();
		if (!world)
			return false;

		vector eyePosition = viewer.GetOrigin() + Vector(0, 1.65, 0);
		vector aimPosition = target.m_vPosition + Vector(0, GetSightAimHeight(), 0);

		if (!IsInFieldOfView(viewer, eyePosition, aimPosition))
			return false;

		// Same place and the same look: a wall that blocked last time
		// still blocks. A step or a turn is a new line, so it traces again.
		if (SightMissFresh(target, agent, viewer, currentTime, sightRetryMs))
			return false;

		if (SightLineClear(world, viewer, eyePosition, aimPosition))
			return true;

		RememberSightMiss(target, agent, viewer, currentTime);
		return false;
	}

	// The center ray clips a door frame or the surface the point sits on.
	// A step to either side is still that point, and a wall blocks all three.
	protected bool SightLineClear(
		notnull BaseWorld world,
		notnull IEntity viewer,
		vector eyePosition,
		vector aimPosition)
	{
		if (SightRayClear(world, viewer, eyePosition, aimPosition))
			return true;

		vector flat = aimPosition - eyePosition;
		flat[1] = 0;
		if (flat.Length() < 0.05)
			return false;

		flat.Normalize();
		vector side = Vector(-flat[2], 0, flat[0]) * 0.25;
		if (SightRayClear(world, viewer, eyePosition, aimPosition + side))
			return true;

		return SightRayClear(world, viewer, eyePosition, aimPosition - side);
	}

	protected bool SightRayClear(
		notnull BaseWorld world,
		notnull IEntity viewer,
		vector eyePosition,
		vector aimPosition)
	{
		vector toAim = aimPosition - eyePosition;
		float distance = toAim.Length();
		if (distance < 0.05)
			return true;

		toAim = toAim * (1 / distance);

		// Start past the soldier's own frame. A ray that begins in the
		// doorway fails or passes with the animation, not the room.
		float inset = 0.4;
		if (inset > distance * 0.45)
			inset = distance * 0.45;

		float traced = distance - inset;
		vector start = eyePosition + (toAim * inset);

		if (!m_SightTrace)
			m_SightTrace = new TraceParam();

		m_SightViewer = viewer;
		m_SightTrace.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		m_SightTrace.Exclude = viewer;
		m_SightTrace.TraceEnt = null;
		m_SightTrace.Start = start;
		m_SightTrace.End = aimPosition;

		float result = world.TraceMove(m_SightTrace, FilterSightTrace);
		m_SightViewer = null;

		// Same graze, every distance. A fraction cutoff gets stricter
		// as the soldier gets closer, so a near point flickers.
		float shortBy = (1 - result) * traced;
		return shortBy <= 0.15;
	}

	protected bool SightMissFresh(
		notnull KK_InteriorTarget target,
		notnull AIAgent agent,
		notnull IEntity viewer,
		float currentTime,
		float sightRetryMs)
	{
		if (!target.m_mSightMissAt || !target.m_mSightMissAt.Contains(agent))
			return false;

		KK_SightMiss miss = target.m_mSightMissAt.Get(agent);
		if (!miss)
			return false;

		if (currentTime - miss.m_fTime >= sightRetryMs)
			return false;

		if (vector.Distance(viewer.GetOrigin(), miss.m_vOrigin) > 0.45)
			return false;

		vector lookDirection = GetLookDirection(viewer);
		lookDirection[1] = 0;
		vector oldLook = miss.m_vLook;
		oldLook[1] = 0;
		if (lookDirection.Length() < 0.01 || oldLook.Length() < 0.01)
			return true;

		lookDirection.Normalize();
		oldLook.Normalize();
		return vector.Dot(lookDirection, oldLook) >= 0.9;
	}

	protected void RememberSightMiss(
		notnull KK_InteriorTarget target,
		notnull AIAgent agent,
		notnull IEntity viewer,
		float currentTime)
	{
		if (!target.m_mSightMissAt)
			target.m_mSightMissAt = new map<AIAgent, ref KK_SightMiss>();

		KK_SightMiss miss = target.m_mSightMissAt.Get(agent);
		if (!miss)
		{
			miss = new KK_SightMiss();
			target.m_mSightMissAt.Set(agent, miss);
		}

		miss.m_fTime = currentTime;
		miss.m_vOrigin = viewer.GetOrigin();
		miss.m_vLook = GetLookDirection(viewer);
	}

	protected bool FilterSightTrace(
		IEntity entity,
		vector start = "0 0 0",
		vector dir = "0 0 0")
	{
		IEntity current = entity;
		int depth;

		while (current && depth < 8)
		{
			if (current == m_SightViewer)
				return false;

			if (ChimeraCharacter.Cast(current))
				return false;

			// An open door's collision often stays in the ray after the
			// panel has swung clear, so the same doorway clears or not.
			BaseDoorComponent door = BaseDoorComponent.Cast(
				current.FindComponent(BaseDoorComponent)
			);
			if (door && (door.IsOpen() || door.CanCharacterPass(0.5)))
				return false;

			current = current.GetParent();
			depth++;
		}

		return true;
	}

	protected bool IsInFieldOfView(
		notnull IEntity viewer,
		vector eyePosition,
		vector aimPosition)
	{
		// 120 degrees horizontally. Pitch is ignored: the aim point sits
		// near the floor, and a nod was dropping points still in front.
		const float HALF_FOV_COS = 0.5;

		vector toTarget = aimPosition - eyePosition;
		toTarget[1] = 0;
		if (toTarget.Length() < 0.05)
			return true;

		toTarget.Normalize();

		vector lookDirection = GetLookDirection(viewer);
		lookDirection[1] = 0;
		if (lookDirection.Length() < 0.01)
		{
			vector transform[4];
			viewer.GetWorldTransform(transform);
			lookDirection = transform[2];
			lookDirection[1] = 0;
		}

		if (lookDirection.Length() < 0.01)
			return false;

		lookDirection.Normalize();
		return vector.Dot(lookDirection, toTarget) >= HALF_FOV_COS;
	}

	protected vector GetLookDirection(notnull IEntity viewer)
	{
		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				viewer.FindComponent(CharacterControllerComponent)
			);

		if (controller)
		{
			CharacterHeadAimingComponent headAim =
				controller.GetHeadAimingComponent();

			if (headAim)
			{
				vector headDirection = headAim.GetAimingDirectionWorld();
				if (headDirection.Length() > 0.01)
					return headDirection;
			}
		}

		vector transform[4];
		viewer.GetWorldTransform(transform);
		return transform[2];
	}

	protected void ReleaseForAmmo(int assignmentIndex)
	{
		KK_InteriorAgentAssignment assignment =
			m_aAssignments[assignmentIndex];

		if (assignment && assignment.m_Agent)
		{
			IEntity body = assignment.m_Agent.GetControlledEntity();
			KK_GarrisonHold.SetPinned(body, false);
			KK_GarrisonHold.SetDoorFiring(body, false);
			KK_GarrisonHold.SetMoveFire(body, false);
			KK_GarrisonHold.SetIgnoringTargets(body, false);
			KK_GarrisonHold.ClearApproachGoal(body);
			m_mAmmoReleased.Set(assignment.m_Agent, -1);
			if (SCR_BaseGameMode.KK_LogEnabled())
			{
				PrintFormat(
					"KK: Clear unit %1 released, no gun ammo",
					assignment.m_Agent
				);
			}
		}

		if (
			assignment &&
			assignment.m_Target &&
			assignment.m_Target.m_eState == KK_EInteriorTargetState.ACTIVE
		)
		{
			assignment.m_Target.m_eState = KK_EInteriorTargetState.PENDING;
		}

		ReleaseAssignment(assignmentIndex);
	}

	protected void ReleaseAssignment(int assignmentIndex)
	{
		KK_InteriorAgentAssignment assignment =
			m_aAssignments[assignmentIndex];

		if (assignment && assignment.m_Agent)
		{
			assignment.m_bFacingApplied = false;
			DropPlant(assignment);

			KK_GarrisonHold.SetClearing(
				assignment.m_Agent.GetControlledEntity(),
				false
			);
			KK_GarrisonHold.SetGarrisonBuilding(
				assignment.m_Agent.GetControlledEntity(),
				null
			);
			KK_PerceptionBoost.Restore(
				assignment.m_Agent,
				m_mPerceptionFactors
			);

			bool spareStillOpen =
				!assignment.m_bClearsPoint &&
				assignment.m_Target &&
				!assignment.m_Target.IsFinished() &&
				assignment.m_Target.m_eState !=
					KK_EInteriorTargetState.DEFERRED;

			if (!spareStillOpen)
				CancelAgentOrder(assignment.m_Agent);
		}

		int removeIndex = m_aAssignments.Find(assignment);
		if (removeIndex >= 0)
			m_aAssignments.Remove(removeIndex);
	}

	protected void FinishAssignment(
		int assignmentIndex,
		bool successful)
	{
		KK_InteriorAgentAssignment assignment =
			m_aAssignments[assignmentIndex];

		if (assignment && assignment.m_Agent)
		{
			assignment.m_bFacingApplied = false;
			DropPlant(assignment);

			KK_GarrisonHold.SetClearing(
				assignment.m_Agent.GetControlledEntity(),
				false
			);
			KK_GarrisonHold.SetGarrisonBuilding(
				assignment.m_Agent.GetControlledEntity(),
				null
			);
			KK_PerceptionBoost.Restore(
				assignment.m_Agent,
				m_mPerceptionFactors
			);
		}

		if (!assignment || !assignment.m_Target)
		{
			m_aAssignments.Remove(assignmentIndex);
			return;
		}

		KK_InteriorTarget target = assignment.m_Target;

		if (assignment.m_Agent)
			CancelAgentOrder(assignment.m_Agent);

		if (successful)
		{
			target.m_eState =
				KK_EInteriorTargetState.VISITED;

			// The room is done. A man who still needs a bandage stays
			// here instead of being pulled into the next cluster.
			if (
				assignment.m_Agent &&
				!RoomNeedsClear(target.m_iFloor, target.m_iCluster)
			)
			{
				KK_GarrisonHold.OfferClearHeal(
					assignment.m_Agent.GetControlledEntity(),
					GetGame().GetWorld().GetWorldTime()
				);
			}

			if (SCR_BaseGameMode.KK_LogEnabled())
				PrintFormat(
					"KK: Interior target visited %1",
					target.m_vPosition
				);
		}
		else
		{
			target.m_iRetries++;

			if (
				target.m_iRetries <
				m_ClearWaypoint.GetMaximumRetries()
			)
			{
				target.m_eState =
					KK_EInteriorTargetState.PENDING;
			}
			else if (
				m_iDeferPassesUsed <
				m_ClearWaypoint.GetDeferRetries()
			)
			{
				if (m_ClearWaypoint.GetFailClusterOnUnreachable())
					DeferRestOfCluster(target);
				else
					DeferTarget(target);
			}
			else
			{
				target.m_eState =
					KK_EInteriorTargetState.UNREACHABLE;

				if (SCR_BaseGameMode.KK_LogEnabled())
					PrintFormat(
						"KK: Interior target marked unreachable %1",
						target.m_vPosition
					);

				if (m_ClearWaypoint.GetFailClusterOnUnreachable())
					FailRestOfCluster(target);
			}
		}

		int removeIndex = m_aAssignments.Find(assignment);
		if (removeIndex >= 0)
			m_aAssignments.Remove(removeIndex);
	}

	protected void DeferTarget(notnull KK_InteriorTarget failedTarget)
	{
		failedTarget.m_eState = KK_EInteriorTargetState.DEFERRED;

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Interior target deferred %1 floor=%2 cluster=%3",
				failedTarget.m_vPosition,
				failedTarget.m_iFloor,
				failedTarget.m_iCluster
			);
	}

	protected void DeferRestOfCluster(notnull KK_InteriorTarget failedTarget)
	{
		DeferTarget(failedTarget);

		if (!m_Plan)
			return;

		int deferredCount;
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target == failedTarget ||
				target.m_iFloor != failedTarget.m_iFloor ||
				target.m_iCluster != failedTarget.m_iCluster ||
				target.IsFinished() ||
				target.m_eState == KK_EInteriorTargetState.DEFERRED
			)
			{
				continue;
			}

			target.m_eState = KK_EInteriorTargetState.DEFERRED;
			deferredCount++;
		}

		for (int i = m_aAssignments.Count() - 1; i >= 0; i--)
		{
			KK_InteriorAgentAssignment assignment = m_aAssignments[i];
			if (
				!assignment ||
				!assignment.m_Target ||
				assignment.m_Target == failedTarget ||
				assignment.m_Target.m_iFloor != failedTarget.m_iFloor ||
				assignment.m_Target.m_iCluster != failedTarget.m_iCluster
			)
			{
				continue;
			}

			if (assignment.m_Agent)
			{
				KK_PerceptionBoost.Restore(
					assignment.m_Agent,
					m_mPerceptionFactors
				);
				CancelAgentOrder(assignment.m_Agent);
			}

			m_aAssignments.Remove(i);
		}

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Floor %1 cluster %2 deferred with the failed node, held %3 other nodes",
				failedTarget.m_iFloor,
				failedTarget.m_iCluster,
				deferredCount
			);
	}

	protected bool ReleaseDeferredTargets()
	{
		if (
			!m_Plan ||
			m_Plan.HasPendingOrActive() ||
			!m_Plan.HasDeferred()
		)
		{
			return false;
		}

		if (m_iDeferPassesUsed < m_ClearWaypoint.GetDeferRetries())
		{
			int released = m_Plan.ReleaseDeferred();
			m_iDeferPassesUsed++;

			if (SCR_BaseGameMode.KK_LogEnabled())
				PrintFormat(
					"KK: Clear retrying %1 deferred nodes, pass %2",
					released,
					m_iDeferPassesUsed
				);

			return true;
		}

		int dropped = m_Plan.FinalizeDeferred();

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Clear dropped %1 deferred nodes",
				dropped
			);

		return false;
	}

	protected void FailRestOfCluster(notnull KK_InteriorTarget failedTarget)
	{
		if (!m_Plan)
			return;

		int failedCount;
		array<ref KK_InteriorTarget> targets = m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (
				!target ||
				target == failedTarget ||
				target.m_iFloor != failedTarget.m_iFloor ||
				target.m_iCluster != failedTarget.m_iCluster ||
				target.IsFinished()
			)
			{
				continue;
			}

			target.m_eState = KK_EInteriorTargetState.UNREACHABLE;
			failedCount++;
		}

		for (int i = m_aAssignments.Count() - 1; i >= 0; i--)
		{
			KK_InteriorAgentAssignment assignment = m_aAssignments[i];
			if (
				!assignment ||
				!assignment.m_Target ||
				assignment.m_Target == failedTarget ||
				assignment.m_Target.m_iFloor != failedTarget.m_iFloor ||
				assignment.m_Target.m_iCluster != failedTarget.m_iCluster
			)
			{
				continue;
			}

			if (assignment.m_Agent)
			{
				DropPlant(assignment);
				KK_GarrisonHold.SetClearing(
					assignment.m_Agent.GetControlledEntity(),
					false
				);
				KK_GarrisonHold.SetGarrisonBuilding(
					assignment.m_Agent.GetControlledEntity(),
					null
				);
				KK_PerceptionBoost.Restore(
					assignment.m_Agent,
					m_mPerceptionFactors
				);
				CancelAgentOrder(assignment.m_Agent);
			}

			m_aAssignments.Remove(i);
		}

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Floor %1 cluster %2 failed with the unreachable node, dropped %3 other nodes",
				failedTarget.m_iFloor,
				failedTarget.m_iCluster,
				failedCount
			);
	}

	protected void ReleaseOrderBuildings()
	{
		foreach (KK_InteriorAgentAssignment assignment : m_aAssignments)
		{
			if (!assignment || !assignment.m_Agent)
				continue;

			KK_GarrisonHold.SetClearing(
				assignment.m_Agent.GetControlledEntity(),
				false
			);
			KK_GarrisonHold.SetGarrisonBuilding(
				assignment.m_Agent.GetControlledEntity(),
				null
			);
		}
	}

	void CancelClear()
	{
		if (m_bCancelled || m_bFinished)
			return;

		m_bCancelled = true;

		ReleaseSquadClearing();
		KK_GarrisonHold.ReleaseOrderGroup(m_Group);
		SendCancelMessagesToAllAgents();
		ReleaseOrderBuildings();
		KK_PerceptionBoost.RestoreAll(m_mPerceptionFactors);
		m_aAssignments.Clear();
		m_mAmmoReleased.Clear();
		LowerWeapons();
		ClearDebug();

		if (SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: Clear Building activity cancelled");

		SCR_AIGroup group = m_Group;
		KK_ClearBuildingWaypoint waypoint = m_ClearWaypoint;

		Fail(true);

		if (
			!KK_CQBOrders.IsRetiringOrder() &&
			group &&
			waypoint &&
			WaypointStillAssigned()
		)
		{
			group.CompleteWaypoint(waypoint);
		}
	}

	protected void CompleteClear()
	{
		if (m_bFinished)
			return;
	
		m_bFinished = true;

		ReleaseSquadClearing();
		KK_GarrisonHold.ReleaseOrderGroup(m_Group);
		SendCancelMessagesToAllAgents();
		ReleaseOrderBuildings();
		KK_PerceptionBoost.RestoreAll(m_mPerceptionFactors);
		m_aAssignments.Clear();
		m_mAmmoReleased.Clear();
		LowerWeapons();
		ClearDebug();
	
		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Clear Building completed for %1",
				m_Building
			);
	
		SCR_AIGroup group = m_Group;
		KK_ClearBuildingWaypoint waypoint = m_ClearWaypoint;
		BaseBuilding building = m_Building;
		vector garrisonPosition;
		bool assignGarrison;

		if (building)
		{
			garrisonPosition =
				SCR_EntityHelper.GetEntityCenterWorld(building);
			assignGarrison = true;
		}

		// Count before completion. The finished clear is still in the queue.
		bool hasNextWaypoint = HasWaypointBesides(group, waypoint);
	
		// Mark the activity failed/finished before removing its waypoint,
		// preventing another utility evaluation from selecting it.
		Fail(true);
	
		if (group && waypoint)
			group.CompleteWaypoint(waypoint);

		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		bool garrisonAfterClear = !mode || mode.KK_GetGarrisonAfterClear();
		bool playerLeads = PlayerLeads(group);

		if (
			assignGarrison &&
			group &&
			!hasNextWaypoint &&
			garrisonAfterClear &&
			!playerLeads
		)
		{
			KK_BuildingOrderService.AssignGarrison(
				group,
				garrisonPosition,
				building
			);
		}
		else if (playerLeads && !hasNextWaypoint && garrisonAfterClear)
		{
			if (SCR_BaseGameMode.KK_LogEnabled())
				Print("KK: Clear finished for a player squad, skipping garrison");
		}
		else if (hasNextWaypoint)
		{
			if (SCR_BaseGameMode.KK_LogEnabled())
				Print("KK: Clear finished with another waypoint queued, skipping garrison");
		}
	}

	// The player group, or the AI group slaved to it. Those soldiers should
	// fall in behind him when the clear is the last order.
	protected bool PlayerLeads(SCR_AIGroup group)
	{
		if (!group)
			return false;

		if (LeaderIsPlayer(group))
			return true;

		SCR_GroupsManagerComponent groups = SCR_GroupsManagerComponent.GetInstance();
		PlayerManager manager = GetGame().GetPlayerManager();
		if (!groups || !manager)
			return false;

		array<int> playerIds = {};
		manager.GetPlayers(playerIds);
		foreach (int playerId : playerIds)
		{
			SCR_AIGroup playerGroup = groups.GetPlayerGroup(playerId);
			if (!playerGroup)
				continue;

			if (playerGroup == group || playerGroup.GetSlave() == group)
				return true;
		}

		return false;
	}

	protected bool LeaderIsPlayer(SCR_AIGroup group)
	{
		if (!group)
			return false;

		IEntity leader = group.GetLeaderEntity();
		if (!leader)
			return false;

		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				leader.FindComponent(CharacterControllerComponent)
			);

		return controller && controller.IsPlayerControlled();
	}

	// Player squads can begin at the aimed point. An AI squad keeps
	// the lowest floor nearest its own position.
	protected bool OrderStart(out vector orderStart)
	{
		orderStart = "0 0 0";

		if (
			!StartFromOrderEnabled() ||
			!PlayerLeads(m_Group) ||
			!m_ClearWaypoint
		)
			return false;

		if (m_ClearWaypoint.HasOrderAim())
			orderStart = m_ClearWaypoint.GetOrderAim();
		else
			orderStart = m_ClearWaypoint.GetOrigin();

		return true;
	}

	protected bool StartFromOrderEnabled()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return true;

		return mode.KK_GetStartFromOrder();
	}

	protected bool GetFilterUnreachableIslands()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return false;

		return mode.KK_GetFilterUnreachableIslands();
	}

	protected bool GetFilterBuildingSurfaces()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return true;

		return mode.KK_GetFilterBuildingSurfaces();
	}

	protected float GetSightVisitRange()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return KK_AgentMove.SIGHT_VISIT_RANGE;

		return mode.KK_GetSightVisitRange();
	}

	protected float GetSightAimHeight()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 0.5;

		return mode.KK_GetSightAimHeight();
	}

	protected bool StopWhenSeen()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return true;

		return mode.KK_GetStopWhenSeen();
	}

	protected bool HasWaypointBesides(
		SCR_AIGroup group,
		AIWaypoint ignoredWaypoint)
	{
		if (!group)
			return false;

		array<AIWaypoint> waypoints = {};
		group.GetWaypoints(waypoints);

		foreach (AIWaypoint waypoint : waypoints)
		{
			if (waypoint && waypoint != ignoredWaypoint)
				return true;
		}

		return false;
	}

	protected void AbortClear(string reason)
	{
		if (m_bFinished)
			return;
	
		m_bFinished = true;
		
		KK_GarrisonHold.ReleaseOrderGroup(m_Group);
		SendCancelMessagesToAllAgents();
		ReleaseOrderBuildings();
		KK_PerceptionBoost.RestoreAll(m_mPerceptionFactors);
		m_aAssignments.Clear();
		m_mAmmoReleased.Clear();
		LowerWeapons();
		ClearDebug();
	
		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat(
				"KK: Clear Building aborted: %1",
				reason
			);
	
		SCR_AIGroup group = m_Group;
		KK_ClearBuildingWaypoint waypoint = m_ClearWaypoint;
	
		Fail(true);
	
		if (group && waypoint)
			group.CompleteWaypoint(waypoint);
	}

	// Drops this activity without completing its waypoint, so a restart
	// can build a new one for the squad as it is now.
	void Supersede()
	{
		if (m_bCancelled || m_bFinished)
			return;

		m_bFinished = true;
		KK_GarrisonHold.ReleaseOrderGroup(m_Group);
		SendCancelMessagesToAllAgents();
		ReleaseOrderBuildings();
		KK_PerceptionBoost.RestoreAll(m_mPerceptionFactors);
		m_aAssignments.Clear();
		m_mAmmoReleased.Clear();
		LowerWeapons();
		ClearDebug();
		SetActionState(EAIActionState.FAILED);
		SetRemoveAction(true);
	}

	// True while this order should keep running. Joining soldiers restart
	// the group activity and the waypoint tree; that is not a cancel.
	bool IsLive()
	{
		if (m_bCancelled || m_bFinished || !m_ClearWaypoint)
			return false;

		EAIActionState state = GetActionState();
		return state != EAIActionState.FAILED &&
			state != EAIActionState.COMPLETED;
	}

	protected bool WaypointStillAssigned()
	{
		if (!m_Group || !m_ClearWaypoint)
			return false;

		array<AIWaypoint> waypoints = {};
		m_Group.GetWaypoints(waypoints);

		foreach (AIWaypoint waypoint : waypoints)
		{
			if (waypoint == m_ClearWaypoint)
				return true;
		}

		return false;
	}

	protected bool OrderWasReplaced()
	{
		return m_ClearWaypoint && m_ClearWaypoint.IsReplaced();
	}

	protected void RetainAfterRestart()
	{
		m_bRetain = true;
		SetActionState(EAIActionState.EVALUATED);
		SetRemoveAction(false);

		if (SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: Clear Building kept running after the group activity restarted");
	}

	override void OnSetActionState(EAIActionState state)
	{
		super.OnSetActionState(state);

		if (!m_bRetain || m_bCancelled || m_bFinished)
			return;

		if (
			state != EAIActionState.FAILED &&
			state != EAIActionState.COMPLETED
		)
		{
			return;
		}

		m_bRetain = false;
		SetActionState(EAIActionState.EVALUATED);
		SetRemoveAction(false);
	}

	override void OnActionDeselected()
	{
		super.OnActionDeselected();

		if (m_bFinished || m_bCancelled)
			return;

		if (!OrderWasReplaced() && WaypointStillAssigned())
		{
			RetainAfterRestart();
			return;
		}

		CancelClear();
	}

	override void OnActionFailed()
	{
		super.OnActionFailed();

		if (m_bFinished || m_bCancelled)
			return;

		if (!OrderWasReplaced() && WaypointStillAssigned())
		{
			RetainAfterRestart();
			return;
		}

		CancelClear();
	}

	override string GetActionDebugInfo()
	{
		if (m_aAssignments.IsEmpty())
			return "KK Clear Building: planning or complete";

		return string.Format(
			"KK Clear Building: %1 active unit assignments",
			m_aAssignments.Count()
		);
	}

	protected void DrawDebug()
	{
		if (!m_Plan)
			return;

#ifdef WORKBENCH
		m_aDebugShapes.Clear();
#else
		KK_InteriorDebugOverlay.Begin();
#endif

		array<ref KK_InteriorTarget> targets =
			m_Plan.GetTargets();

		foreach (KK_InteriorTarget target : targets)
		{
			if (!target)
				continue;

			int color = GetDebugColor(target);
			float radius = 0.25;

			if (
				target.m_eState ==
				KK_EInteriorTargetState.ACTIVE
			)
			{
				radius = 0.4;
			}
			else if (
				target.m_eState ==
				KK_EInteriorTargetState.VISITED
			)
			{
				radius = 0.15;
			}

			vector markerPosition =
				target.m_vPosition + Vector(0, 0.35, 0);

			DebugSphere(markerPosition, radius, color);
		}

		foreach (
			KK_InteriorAgentAssignment assignment :
			m_aAssignments
		)
		{
			if (
				!assignment ||
				!assignment.m_Agent ||
				!assignment.m_Target ||
				!assignment.m_Agent.GetControlledEntity()
			)
			{
				continue;
			}

			vector unitPosition =
				assignment.m_Agent.GetControlledEntity().GetOrigin() +
				Vector(0, 1.6, 0);

			DebugArrow(
				unitPosition,
				assignment.m_Target.m_vPosition + Vector(0, 0.35, 0),
				0xFFFFFF00
			);
		}

#ifndef WORKBENCH
		KK_InteriorDebugOverlay.Commit();
#endif
	}

	protected void DebugSphere(vector origin, float radius, int color)
	{
#ifdef WORKBENCH
		ShapeFlags shapeFlags =
			ShapeFlags.NOZBUFFER |
			ShapeFlags.TRANSP |
			ShapeFlags.NOOUTLINE |
			ShapeFlags.VISIBLE;
		m_aDebugShapes.Insert(
			Shape.CreateSphere(color, shapeFlags, origin, radius)
		);
#else
		KK_InteriorDebugOverlay.Disc(origin, radius, color);
#endif
	}

	protected void DebugArrow(vector from, vector to, int color)
	{
#ifdef WORKBENCH
		m_aDebugShapes.Insert(
			Shape.CreateArrow(
				from,
				to,
				0.15,
				color,
				ShapeFlags.NOZBUFFER | ShapeFlags.VISIBLE
			)
		);
#else
		KK_InteriorDebugOverlay.Line(from, to, color);
#endif
	}

	protected void ClearDebug()
	{
		m_aDebugShapes.Clear();
#ifndef WORKBENCH
		if (KK_InteriorDebugOverlay.Owns(m_iDebugToken))
			KK_InteriorDebugOverlay.Hide();
#endif
	}

	protected int GetDebugColor(notnull KK_InteriorTarget target)
	{
		if (
			target.m_eState ==
			KK_EInteriorTargetState.VISITED
		)
		{
			return 0xFF44FF44;
		}

		if (
			target.m_eState ==
			KK_EInteriorTargetState.UNREACHABLE
		)
		{
			return 0xFFFF3333;
		}

		if (
			target.m_eState ==
			KK_EInteriorTargetState.DEFERRED
		)
		{
			return 0xFFCC66FF;
		}

		if (
			target.m_eState ==
			KK_EInteriorTargetState.ACTIVE
		)
		{
			return 0xFFFFFF00;
		}

		return 0xFF00DDFF;
	}
}