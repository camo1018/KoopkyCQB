class KK_AttackPair
{
	int m_iIndex;
	ref array<AIAgent> m_aAgents;
	vector m_vGoal;
	bool m_bHasGoal;
	bool m_bPaused;
	bool m_bHolding;
	bool m_bArrived;
	float m_fPauseSince;
	float m_fFirstStopAt;
	float m_fRifleAt;
	int m_iSide;
	float m_fLastOrderAt;
	float m_fStillSince;
	vector m_vStillPosition;
	int m_iNudges;
	float m_fProgressBoost;
	// Contact ended. The lead waits. The pair forms on him before the next step.
	bool m_bRegroup;
	float m_fRegroupSince;
	// This pair was engaging. The resume clock runs once that stops.
	bool m_bWasEngaging;
	float m_fResumeAt;

	void KK_AttackPair()
	{
		m_aAgents = new array<AIAgent>();
		m_iSide = 1;
	}
}

// Advance steps one soldier. His partner can be across the squad.
// A shared pair goal made him stand until that partner arrived.
class KK_AttackMover
{
	vector m_vGoal;
	bool m_bHasGoal;
	bool m_bPaused;
	bool m_bArrived;
	float m_fPauseSince;
	int m_iSide;
	float m_fLastOrderAt;
	float m_fStillSince;
	vector m_vStillPosition;
	float m_fBestGoalDist;
	float m_fBestPathDist;
	int m_iNudges;
	float m_fProgressBoost;
	// This step is the one on the point. He holds his own lane there.
	bool m_bFinal;
	// Waiting because the next step would leave an engaging pair behind.
	bool m_bDeviationHold;
	// Last thing MaintainAgent did with his feet. Verbose draws it.
	string m_sFeet;

	void KK_AttackMover()
	{
		m_iSide = 1;
		m_fBestGoalDist = -1;
		m_fBestPathDist = -1;
	}
}

class KK_AttackThought
{
	AIAgent m_Agent;
	string m_sText;
	int m_iColor;
	vector m_vGoal;
	bool m_bHasGoal;
	bool m_bCover;
}

class KK_AttackActivity : SCR_AIActivityBase
{
	protected KK_AttackWaypoint m_AttackWaypoint;
	protected SCR_AIGroup m_Group;
	protected AIPathfindingComponent m_Pathfinding;

	protected ref array<ref KK_AttackPair> m_aPairs = {};
	protected ref map<AIAgent, int> m_mPairOf = new map<AIAgent, int>();
	protected ref map<AIAgent, ref KK_AttackMover> m_mMovers =
		new map<AIAgent, ref KK_AttackMover>();
	protected ref map<AIAgent, ref KK_FormationSplit> m_mSoloHandlers =
		new map<AIAgent, ref KK_FormationSplit>();
	protected ref map<AIAgent, IEntity> m_mDoors =
		new map<AIAgent, IEntity>();
	protected ref set<AIAgent> m_Crouched = new set<AIAgent>();
	// Stance already asked for, and when that ask went out. A second ask
	// while the body is still changing restarts the crouch or the stand.
	protected ref map<AIAgent, ECharacterStance> m_mStanceAsk = new map<AIAgent, ECharacterStance>();
	protected ref map<AIAgent, float> m_mStanceAskAt = new map<AIAgent, float>();
	protected static const float STANCE_ASK_RETRY_MS = 900;
	// A bound member who has reached his own slot. His partner may still be
	// sprinting. The map value is the last time his stay was issued.
	protected ref map<AIAgent, float> m_mSettledAt = new map<AIAgent, float>();
	// On the take cover point, and handed to the attack. The push skips him
	// even when the rest of the squad is still on the way. Until the attack
	// has a target, he is not in this set: he is walking to cover there.
	protected ref set<AIAgent> m_Released = new set<AIAgent>();
	protected ref map<AIAgent, float> m_mReturnAt = new map<AIAgent, float>();
	protected ref map<AIAgent, float> m_mCoverAt = new map<AIAgent, float>();
	// Cover spots around the point, in order around the circle. Each man
	// who arrives takes the next one.
	// Advance and bound. A man in contact walks here and fights, instead
	// of keeping the step toward the waypoint. Take cover does not use it.
	protected ref map<AIAgent, vector> m_mContactCover = new map<AIAgent, vector>();
	// Cover chosen only to hide him while he heals. A fighting spot that
	// still sees the threat does not count.
	protected ref map<AIAgent, vector> m_mHealCover = new map<AIAgent, vector>();
	protected ref map<AIAgent, float> m_mHealCoverStillAt = new map<AIAgent, float>();
	protected ref map<AIAgent, float> m_mHealCoverOrder = new map<AIAgent, float>();
	// Flat direction from the man toward the wall he took. The lean uses it.
	protected ref map<AIAgent, vector> m_mContactWall = new map<AIAgent, vector>();
	// 3 building, 2 tall object, 1 road or ground, missing when he has no spot.
	protected ref map<AIAgent, int> m_mContactKind = new map<AIAgent, int>();
	// Interior post taken as cover. The index is into that building's plan.
	protected ref map<AIAgent, BaseBuilding> m_mPostBuilding = new map<AIAgent, BaseBuilding>();
	protected ref map<AIAgent, int> m_mPostIndex = new map<AIAgent, int>();
	protected ref map<BaseBuilding, ref KK_BuildingInteriorPlan> m_mCoverPlans =
		new map<BaseBuilding, ref KK_BuildingInteriorPlan>();
	protected ref set<BaseBuilding> m_FailedCoverPlans = new set<BaseBuilding>();
	protected bool m_bCoverPost;
	protected BaseBuilding m_CoverPostBuilding;
	protected int m_iCoverPost;
	protected ref map<AIAgent, float> m_mContactOrder = new map<AIAgent, float>();
	protected ref set<AIAgent> m_WasContact = new set<AIAgent>();
	// Last time this man could see his target. Lost sight uses the out-of-sight wait.
	protected ref map<AIAgent, float> m_mSeenAt = new map<AIAgent, float>();
	protected ref set<AIAgent> m_CoverRotating = new set<AIAgent>();
	protected ref map<AIAgent, float> m_mRegroupAt = new map<AIAgent, float>();
	protected ref map<AIAgent, float> m_mCoverHold = new map<AIAgent, float>();
	protected ref map<AIAgent, float> m_mCoverMissAt = new map<AIAgent, float>();
	protected ref map<AIAgent, float> m_mCoverDetourAt = new map<AIAgent, float>();
	protected ref map<AIAgent, float> m_mCoverDetourCool = new map<AIAgent, float>();
	protected ref map<AIAgent, float> m_mCoverStillAt = new map<AIAgent, float>();
	protected ref map<AIAgent, float> m_mCoverPathWaitAt = new map<AIAgent, float>();
	protected ref map<AIAgent, vector> m_mCoverPathWaitSpot = new map<AIAgent, vector>();
	protected static const float COVER_MISS_COOLDOWN_MS = 1500;
	protected ref map<AIAgent, EMovementType> m_mDynamicSpeed = new map<AIAgent, EMovementType>();
	protected ref map<AIAgent, bool> m_mNearbyCover = new map<AIAgent, bool>();
	protected ref map<AIAgent, float> m_mNearbyCoverAt = new map<AIAgent, float>();
	protected ref map<AIAgent, vector> m_mNearbyCoverPos = new map<AIAgent, vector>();
	protected static const float SPEED_HYSTERESIS = 4.0;
	protected static const float NEARBY_COVER_CACHE_MS = 500;
	protected static const float NEARBY_COVER_MOVE = 1.5;
	// World time of the landed hit this man already left cover for.
	protected ref map<AIAgent, float> m_mShotCoverAt = new map<AIAgent, float>();
	// When that leave last ran. Hits inside the cooldown are swallowed.
	protected ref map<AIAgent, float> m_mShotSearchAt = new map<AIAgent, float>();
	// When this man's contact started, if he is the one who returns fire.
	// The rest of the pair do not get a stamp and go straight to cover.
	protected ref map<AIAgent, float> m_mReturnFireSince = new map<AIAgent, float>();
	// Already left one cover for the next. A close enemy does not plant him again.
	// Who is standing because a crouch at this spot obstructed the weapon.
	protected ref set<AIAgent> m_BarrelStand = new set<AIAgent>();
	// When standing weapon obstruction started while planted at cover.
	protected ref map<AIAgent, float> m_mBarrelObstructAt = new map<AIAgent, float>();
	// How many times this soldier backed off from the current cover spot.
	protected ref map<AIAgent, int> m_mBarrelBackoffs = new map<AIAgent, int>();
	// Active short step back to clear weapon obstruction against a wall.
	protected ref set<AIAgent> m_BarrelBackoff = new set<AIAgent>();
	// Cooldown after a failed back-off / alternate cover search.
	protected ref map<AIAgent, float> m_mBarrelBackoffCool = new map<AIAgent, float>();
	protected bool m_bSkipCover;
	protected vector m_vSkipCover;
	// Cover he left when the contact ended. The next pick will not
	// walk him back into it. The stamp is how long that refusal lasts.
	protected ref map<AIAgent, vector> m_mLeftCover = new map<AIAgent, vector>();
	protected ref map<AIAgent, float> m_mLeftCoverAt = new map<AIAgent, float>();
	protected bool m_bLeftCover;
	protected vector m_vLeftCover;
	protected static const float LEFT_COVER_MS = 18000;
	protected bool m_bCoverFought;
	protected float m_fFightClearSince;
	protected ref map<AIAgent, float> m_mPerceptionFactors =
		new map<AIAgent, float>();
	protected bool m_bPassageOn;
	protected ref map<AIAgent, ref KK_PassageOrder> m_mPassageOrders;

	protected ref TraceParam m_CoverTrace;

	protected vector m_vOrigin;
	protected vector m_vTarget;
	protected bool m_bOriginSet;
	protected bool m_bNoted;
	protected bool m_bFinished;
	protected bool m_bCancelled;
	protected bool m_bRetain;
	protected int m_iRunner;
	protected KK_EAttackPace m_eApplied;
	protected bool m_bPaceSet;
	protected bool m_bAtPoint;

	// Last place the squad knew an enemy, for the contact maneuver.
	protected vector m_vKnownThreat;
	protected float m_fKnownThreatAt;
	protected bool m_bKnownThreat;
	// Debug log. Threat, gap, and engaging holds print on the edge only.
	protected bool m_bThreatLogged;
	protected vector m_vLoggedThreat;
	protected bool m_bLoggedAllEngaging;
	protected bool m_bLoggedGap;
	protected ref map<AIAgent, string> m_mLogNote = new map<AIAgent, string>();
	// Set by the last PlanGoal call. The mover copies it onto its own step.
	protected bool m_bLastPlanFinal;
	protected float m_fEmptySince;
	// Wall time of the last CustomEvaluate. Engage plants freeze move
	// clocks by this frame's delta so stuck, pause, and handoff wait.
	protected float m_fEvalAt;
	protected float m_fEvalDt;
	// Medic and the men he is treating. The push does not issue their step.
	protected ref set<AIAgent> m_Treatment = new set<AIAgent>();
	protected AIAgent m_Medic;
	protected AIAgent m_MedicPatient;
	protected float m_fMedicOrderAt;
	protected bool m_bMedicHeld;
	// A helper this close can leave the push for a man who cannot treat himself.
	protected static const float MEDIC_NEAR_M = 40;
	protected static const float MEDIC_TREAT_M = 2.5;
	protected ref array<ref Shape> m_aThoughtShapes = {};
	protected ref array<ref KK_AttackThought> m_aThoughts = {};
	protected bool m_bThoughtTick;

	protected static const float STEP_REACH = 4;
	// Close enough to the cover spot to plant. Looser than this and he
	// stops short of the wall and stands in the open.
	protected static const float COVER_REACH = 1.25;
	protected static const float COVER_SNAP_REACH = 0.65;
	protected static const float COVER_SNAP_STOP = 0.25;
	protected static const float COVER_SNAP_SETTLE_MS = 500;
	// Once he has planted, a crouch or a bump inside this does not send him again.
	// Also where he drops out of sprint to raise his rifle as he arrives.
	protected float CoverStick()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 2.75;

		return mode.KK_GetCoverStick();
	}
	// How long the designated man shoots in the open before he runs for cover.
	protected float ReturnFireMs()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 1200;

		return mode.KK_GetReturnFire() * 1000;
	}
	// After leaving cover on lost contact, shoot first on re-contact inside
	// this window instead of immediately diving back into cover.
	protected float CoverRecontactShootMs()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 6000;

		return mode.KK_GetCoverRecontactShoot() * 1000;
	}
	// Inside this, cover loses. He has to shoot.
	protected float CloseRange()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 9;

		return mode.KK_GetAttackCloseRange();
	}

	protected float SprintRange()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 60;

		return mode.KK_GetAttackSprintRange();
	}

	protected float WalkRange()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 20;

		return mode.KK_GetAttackWalkRange();
	}

	protected float OpenCoverRadius()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 5;

		return mode.KK_GetAttackOpenCoverRadius();
	}
	// Men at the point stand this far apart. Closer than this and the
	// squad stacks on one corner.
	// After the last target drops, keep the attack in charge this long
	// so a flicker does not plant him back in the cover.
	protected static const float FIGHT_CLEAR_MS = 4000;
	// Threatened at the point, and the round still cannot reach him.
	// He leaves that cover instead of standing in it.
	protected static const float COVER_LANE_STUCK_MS = 2000;
	// A landed hit sends him at least this far from the spot he is standing on.
	protected static const float COVER_SHOT_AWAY = 8;
	// Further hits inside this do not start another cover search.
	protected static const float COVER_SHOT_COOLDOWN_MS = 4000;
	// Visible enemy inside this range and forward cone. Contact starts from
	// that sighting, and a cover path that keeps heading into him is aborted.
	protected static const float COVER_PATH_THREAT_RANGE = 45;
	protected static const float COVER_PATH_THREAT_DOT = 0.55;
	// Abort a cover only when the nav path keeps going straight at a known
	// threat. A path that merely angles toward him stays on this spot.
	protected static const float COVER_DETOUR_ABORT_RANGE = 60;
	protected static const float COVER_DETOUR_ABORT_DOT = 0.87;
	protected static const float COVER_DETOUR_ABORT_MS = 1500;
	protected static const float COVER_DETOUR_COOLDOWN_MS = 4000;
	protected static const float COVER_STUCK_ABORT_MS = 4000;
	// Pathfinding can take longer than a stall. Keep this spot while the
	// route is still being found.
	protected static const float COVER_PATH_WAIT_MS = 8000;
	protected static const float COVER_BARREL_BACKOFF_MS = 400;
	protected static const float COVER_BACKOFF_SETTLE_MS = 1200;
	protected static const float COVER_BARREL_BACKOFF_COOL_MS = 2000;
	protected static const int COVER_BARREL_MAX_BACKOFFS = 3;
	// Below this he has stopped. Faster than this he is still on the sprint,
	// and taking the sprint flag off turns that move into a sidestep.
	protected static const float MEMBER_STOP = 1.25;
	// Long enough that a raise already in progress is not restarted. The
	// crouch on a bound stop can eat the first one, and this sends another
	// while the rifle is still down.
	protected static const float OVERWATCH_RAISE_MS = 800;
	protected static const float STUCK_MS = 8000;
	// Standing on a step this long means the path never started. Shorter
	// than this, a gate or a fence is still being solved, and a sideways
	// nudge replaces that request.
	protected static const float STAND_NUDGE_MS = 5000;
	protected static const float EMPTY_MS = 10000;
	protected static const float SCAN_AHEAD = 40;
	protected static const float SCAN_ASIDE = 30;
	// Below an unidentified-target look (50) and an enemy look (80). Above
	// a danger glance (20) and the lane scan, so a seen man wins the head
	// without restarting the look the attack behavior already owns.
	protected static const float LANE_LOOK = 4;

	void KK_AttackActivity(
		SCR_AIGroupUtilityComponent utility,
		AIWaypoint relatedWaypoint)
	{
		m_AttackWaypoint = KK_AttackWaypoint.Cast(relatedWaypoint);
		m_Group = SCR_AIGroup.Cast(utility.GetAIAgent());

		if (m_Group)
		{
			m_Pathfinding = AIPathfindingComponent.Cast(
				m_Group.FindComponent(AIPathfindingComponent)
			);
		}

		if (m_AttackWaypoint && m_Group)
		{
			m_AttackWaypoint.ApplyScenarioSettings();

			KK_EAttackPace noted;
			if (KK_CQBOrders.ConsumeAttackPace(m_Group, noted))
				m_AttackWaypoint.SetPace(noted);
		}

		SetPriority(SCR_AIActionBase.PRIORITY_LEVEL_GAMEMASTER);
		SetPriorityLevel(SCR_AIActionBase.PRIORITY_LEVEL_GAMEMASTER);
	}

	override void OnActionSelected()
	{
		super.OnActionSelected();

		if (m_bFinished || m_bCancelled || !m_AttackWaypoint)
			return;

		if (m_bNoted)
			return;

		m_bNoted = true;
		KK_GarrisonHold.NoteOrderGroup(m_Group);

		if (SCR_BaseGameMode.KK_LogEnabled())
		{
			PrintFormat(
				"KK: Attack activity selected at %1 pace %2",
				m_AttackWaypoint.GetOrigin(),
				m_AttackWaypoint.GetPace()
			);
		}
	}

	override float CustomEvaluate()
	{
		if (m_bFinished || m_bCancelled || !m_Group || !m_AttackWaypoint)
			return 0;

		if (OrderWasReplaced())
		{
			CancelAttack();
			return 0;
		}

		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();

		if (m_fEvalAt > 0 && now >= m_fEvalAt)
			m_fEvalDt = now - m_fEvalAt;
		else
			m_fEvalDt = 0;
		m_fEvalAt = now;

		RefreshPairs();

		if (!HasSoldiers())
		{
			if (m_fEmptySince <= 0)
				m_fEmptySince = now;
			else if (now - m_fEmptySince >= EMPTY_MS)
				AbortAttack("no soldiers");

			DrawAttackDebug();
			return GetPriority();
		}

		m_fEmptySince = 0;
		ResolveAttackPassage();

		if (!m_bOriginSet)
			CaptureOrigin();

		// On the point with another order behind this one, the push ends
		// and that order starts. With nothing queued, every pace holds
		// the way take cover does, and the attack stays in charge.
		// A medic left behind holds that handoff until he and the wounded
		// man are in, and until the squad has treated what it can.
		bool startedOnPoint = FlatDistance(m_vOrigin, m_vTarget) <= Arrival();
		bool squadAtPoint = m_bAtPoint || startedOnPoint || AllNearTarget();
		bool waypointFollows = HasFollowingWaypoint();
		bool medic = KK_GarrisonHold.AttackMedicEnabled();
		bool contact = SquadContactOpen();
		if (!medic)
			EndTreatment();
		else
			UpdateTreatment(now);

		foreach (KK_AttackPair healPair : m_aPairs)
		{
			if (!healPair)
				continue;

			foreach (AIAgent healAgent : healPair.m_aAgents)
			{
				KK_GarrisonHold.SetAttackCombat(
					healAgent,
					SoldierContact(healAgent) || contact
				);
				KK_GarrisonHold.SetAttackHealOpen(healAgent, AttackHealReady(healAgent));
			}
		}

		// Heal is opened first. Engage then sees a man who is already
		// bandaging, or about to, and leaves his hands alone.
		foreach (KK_AttackPair engagePair : m_aPairs)
		{
			if (!engagePair)
				continue;

			foreach (AIAgent engageAgent : engagePair.m_aAgents)
				KK_GarrisonHold.PressPerceivedEnemy(engageAgent);
		}

		DriveTreatment(now);

		bool fightersIn = FightersInside();
		if (!medic && squadAtPoint && waypointFollows)
		{
			if (SquadHealBusy())
			{
				UpdateArrivals(now);
				DrawAttackDebug();
				return GetPriority();
			}

			CompleteAttack();
			return 0;
		}

		if (medic && waypointFollows && (fightersIn || squadAtPoint))
		{
			if (contact)
			{
				if ((squadAtPoint || WalkersInside()) && !TreatmentBlocksHandoff() && !SquadHealBusy())
				{
					CompleteAttack();
					return 0;
				}
			}
			else
			{
				UpdateArrivals(now);
				RecallStragglers(now);
				if (!TreatmentBlocksHandoff() && !SquadHealBusy() && WalkersInside())
				{
					CompleteAttack();
					return 0;
				}

				DrawAttackDebug();
				return GetPriority();
			}
		}

		NotePaceChange();

		// Take cover plants as each man arrives. Advance and bound keep
		// their push until the squad is there, then use that same plant.
		bool holdAtPoint = !waypointFollows && (IsTakeCover() || squadAtPoint || (medic && fightersIn));
		if (holdAtPoint)
		{
			UpdateArrivals(now);
			if (medic)
				RecallStragglers(now);
		}

		// Finish distance ends the push. After that, only the return distance
		// pulls them back. Leaving the finish radius must not restart the push.
		bool pushFinished = squadAtPoint || (medic && fightersIn);
		if (holdAtPoint && pushFinished)
		{
			if (!m_bAtPoint && SCR_BaseGameMode.KK_LogEnabled())
				Print("KK: Attack squad is on the point and holding");

			m_bAtPoint = true;
			DrawAttackDebug();
			return GetPriority();
		}

		if (IsLeapfrog())
			UpdateBound(now);
		else if (IsTakeCover())
			UpdateSoloBound(now);
		else
			UpdateAdvance(now);

		DrawAttackDebug();
		return GetPriority();
	}

	// One line over each soldier: the pace, his pair, whether this bound
	// is his, and the reason his feet are doing what they are doing. The
	// arrow runs to the spot he is actually going: the cover he chose, or
	// his slot on the step. The attack debug checkbox on the game mode
	// owns it. The words are redrawn every frame. The decision itself
	// only changes when this activity evaluates.
	protected void DrawAttackDebug()
	{
		// The push, the bound, and the stay all write a move during this
		// pass. A dry gun has to be the last of those, or he keeps the
		// step toward the waypoint while the magazine is out.
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent)
					continue;

				IEntity body = agent.GetControlledEntity();
				if (!body || !KK_GarrisonHold.CannotShoot(body))
					continue;

				KK_GarrisonHold.SteerAttackReload(body);
			}
		}

		if (!m_aThoughts)
			m_aThoughts = new array<ref KK_AttackThought>();
		m_aThoughts.Clear();

		LogSoldierReasons();

		if (!KK_GarrisonHold.AttackDebugEnabled())
		{
			StopThoughts();
			return;
		}

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent || !agent.GetControlledEntity())
					continue;

				KK_AttackThought thought = new KK_AttackThought();
				thought.m_Agent = agent;
				thought.m_sText = ThoughtLine(agent, pair);
				thought.m_iColor = 0xFFFFFF40;
				if (IsLeapfrog() && pair.m_iIndex == m_iRunner)
					thought.m_iColor = 0xFF40C0FF;
				else if (IsLeapfrog())
					thought.m_iColor = 0xFF40FF80;

				vector goal;
				vector reloadGoal;
				bool healCover = m_mHealCover.Contains(agent);
				bool reloadCover = KK_GarrisonHold.AttackReloadGoal(agent.GetControlledEntity(), reloadGoal);
				thought.m_bCover = healCover || reloadCover || m_mContactCover.Contains(agent);
				thought.m_bHasGoal = WantedGoal(agent, pair, goal);
				thought.m_vGoal = goal;
				if (thought.m_bHasGoal)
				{
					string kind = "step";
					if (healCover)
						kind = "heal cover";
					else if (reloadCover)
						kind = "reload cover";
					else if (thought.m_bCover)
						kind = "cover";
					thought.m_sText = string.Format("%1\n%2", kind, thought.m_sText);
				}
				m_aThoughts.Insert(thought);
			}
		}

		if (m_aThoughts.IsEmpty())
		{
			StopThoughts();
			return;
		}

		if (m_bThoughtTick)
			return;

		m_bThoughtTick = true;
		GetGame().GetCallqueue().CallLater(ThoughtTick, 0, true);
	}

	protected void ThoughtTick()
	{
		if (!m_bThoughtTick)
			return;

		if (!KK_GarrisonHold.AttackDebugEnabled() || m_bFinished || m_bCancelled)
		{
			StopThoughts();
			return;
		}

		PaintThoughts();
	}

	protected void PaintThoughts()
	{
		if (!m_aThoughtShapes)
			m_aThoughtShapes = new array<ref Shape>();
		m_aThoughtShapes.Clear();

		BaseWorld world = GetGame().GetWorld();
		if (!world || !m_aThoughts)
			return;

		foreach (KK_AttackThought thought : m_aThoughts)
		{
			if (!thought || !thought.m_Agent)
				continue;

			IEntity body = thought.m_Agent.GetControlledEntity();
			if (!body)
				continue;

			vector head = body.GetOrigin();
			head[1] = head[1] + 2.05;

			DebugTextWorldSpace.Create(
				world,
				thought.m_sText,
				DebugTextFlags.FACE_CAMERA | DebugTextFlags.ONCE | DebugTextFlags.CENTER,
				head[0],
				head[1],
				head[2],
				ThoughtTextSize(world, head),
				thought.m_iColor,
				0xAA000000
			);

			if (!thought.m_bHasGoal)
				continue;

			vector feet = body.GetOrigin();
			feet[1] = feet[1] + 0.15;
			vector goal = thought.m_vGoal;
			goal[1] = goal[1] + 0.15;
			int arrow = thought.m_iColor;
			if (thought.m_bCover)
				arrow = 0xFFFF8040;
			m_aThoughtShapes.Insert(
				Shape.CreateArrow(
					feet,
					goal,
					0.12,
					arrow,
					ShapeFlags.NOZBUFFER | ShapeFlags.VISIBLE
				)
			);
		}
	}

	// Pixel size stays readable up close and shrinks with distance so a
	// squad across the map does not fill the view. Full size through
	// about 25 m, then down to a small floor past that.
	protected float ThoughtTextSize(BaseWorld world, vector head)
	{
		vector cam[4];
		world.GetCurrentCamera(cam);
		if (cam[3] == vector.Zero)
			return 14;

		float dist = vector.Distance(cam[3], head);
		if (dist < 1)
			return 14;

		return Math.Clamp(14 * (25 / dist), 4, 14);
	}

	protected void StopThoughts()
	{
		m_bThoughtTick = false;
		GetGame().GetCallqueue().Remove(ThoughtTick);
		m_aThoughts = {};
		if (m_aThoughtShapes)
			m_aThoughtShapes.Clear();
	}

	// Heal cover while he has a spot, then reload cover or fighting cover.
	// Otherwise the slot he was ordered on the step.
	protected bool WantedGoal(notnull AIAgent agent, notnull KK_AttackPair pair, out vector goal)
	{
		goal = vector.Zero;
		if (m_mHealCover.Contains(agent))
		{
			goal = m_mHealCover.Get(agent);
			return true;
		}

		IEntity body = agent.GetControlledEntity();
		if (body && KK_GarrisonHold.AttackReloadGoal(body, goal))
			return true;

		if (m_mContactCover.Contains(agent))
		{
			goal = m_mContactCover.Get(agent);
			return true;
		}

		vector axis;
		vector right;
		bool sided = BuildAxis(axis, right);
		float side = 0;
		if (sided)
			side = MemberSide(pair, agent);

		KK_AttackMover mover = MoverFor(agent);
		if (mover.m_bHasGoal)
		{
			goal = mover.m_vGoal;
			if (sided)
				goal = goal + (right * side);
			return true;
		}

		if (!pair.m_bHasGoal)
			return false;

		goal = pair.m_vGoal;
		if (sided)
			goal = goal + (right * side);
		return true;
	}

	protected string ThoughtLine(notnull AIAgent agent, notnull KK_AttackPair pair)
	{
		string pace = "advance";
		if (IsTakeCover())
			pace = "take cover";
		else if (PushByBounds())
			pace = "bound";

		string role = "stepping";
		if (m_bAtPoint)
			role = "holding the point";
		else if (IsLeapfrog() && pair.m_iIndex == m_iRunner)
			role = "this bound";
		else if (IsLeapfrog())
			role = "overwatch";

		KK_AttackMover mover = MoverFor(agent);
		string why = "closing on the step";

		IEntity body = agent.GetControlledEntity();
		vector reloadGoal;
		IEntity closeEnemy;
		vector closeAim;
		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();
		if (IsReleased(agent))
			why = "on the point, fighting";
		else if (ServingTreatment(agent))
			why = TreatmentWhy(agent);
		else if (KK_GarrisonHold.HealPreparing(agent))
			why = "preparing to heal";
		else if (KK_GarrisonHold.HealStillOpen(agent))
			why = "healing";
		else if (
			body &&
			KK_GarrisonHold.CanSelfHeal(agent) &&
			KK_GarrisonHold.HealAfterHitReady(agent) &&
			(SoldierContact(agent) || SquadContactOpen()) &&
			!AtHealCover(agent)
		)
		{
			if (m_mHealCover.Contains(agent))
				why = "going to heal cover";
			else
				why = "looking for heal cover";
		}
		else if (body && KK_GarrisonHold.AttackReloadGoal(body, reloadGoal))
			why = "reloading, running to cover";
		else if (SoldierContact(agent) && !m_mContactCover.Contains(agent))
			why = "contact, no cover found";
		else if (m_BarrelBackoff.Contains(agent))
			why = "contact, backing off cover";
		else if (body && KK_GarrisonHold.SpottedWithinAttackClose(body, closeEnemy, closeAim))
			why = "contact, enemy close";
		else if (
			m_mReturnFireSince.Contains(agent) &&
			now - m_mReturnFireSince.Get(agent) < ReturnFireMs()
		)
			why = "contact, shooting before cover";
		else if (
			m_mContactCover.Contains(agent) &&
			body &&
			!KK_GarrisonHold.IsCoverScramble(body) &&
			FlatDistance(body.GetOrigin(), m_mContactCover.Get(agent)) > COVER_SNAP_REACH &&
			!KK_GarrisonHold.CoverSprintPathReady(body, m_mContactCover.Get(agent))
		)
			why = "contact, combat moving";
		else if (m_mContactCover.Contains(agent))
			why = "contact, running to cover";
		else if (mover.m_bDeviationHold)
			why = "held, ahead of the other pair";
		else if (EngagePlantHolds(agent))
			why = "planted, engage owns his feet";
		else if (pair.m_bRegroup)
			why = "forming on the lead";
		else if (PairEngaging(pair))
			why = "pair in contact, step waits";
		else if (PairResumeWait(pair))
			why = "contact ended, waiting to move";
		else if (mover.m_bArrived || pair.m_bArrived)
			why = "arrived, scanning the lane";
		else if (m_mSettledAt.Contains(agent))
			why = "at his slot, rifle up";
		else if (mover.m_bPaused || pair.m_bPaused)
			why = "paused after the step, scanning";
		else if (!mover.m_bHasGoal && !pair.m_bHasGoal)
			why = "picking the next step";

		string line = string.Format(
			"%1\n%2   pair %3   %4\n%5",
			SoldierName(agent),
			pace,
			pair.m_iIndex,
			role,
			why
		);

		if (!KK_GarrisonHold.AttackDebugVerbose())
			return line;

		return line + "\n" + VerboseLine(agent, pair, mover);
	}

	// Numbers behind the one-line reason. This is what shows a step that
	// is ordered while his body is still standing after a fight.
	protected string VerboseLine(
		notnull AIAgent agent,
		notnull KK_AttackPair pair,
		notnull KK_AttackMover mover)
	{
		IEntity body = agent.GetControlledEntity();
		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();

		float dist = -1;
		vector goal;
		bool hasGoal = body && WantedGoal(agent, pair, goal);
		if (hasGoal)
			dist = FlatDistance(body.GetOrigin(), goal);

		float speed = 0;
		if (body)
			speed = FlatSpeed(agent);

		float still = 0;
		if (mover.m_fStillSince > 0)
			still = (now - mover.m_fStillSince) / 1000;

		float ordered = -1;
		if (mover.m_fLastOrderAt > 0)
			ordered = (now - mover.m_fLastOrderAt) / 1000;

		string feet = mover.m_sFeet;
		if (feet == "")
			feet = "no feet note";

		string stance = "no body";
		bool pinned = false;
		bool sprint = false;
		bool raised = false;
		if (body)
		{
			stance = StanceName(body);
			pinned = KK_GarrisonHold.IsPinned(body);
			sprint = KK_GarrisonHold.IsBoundSprint(body);
			raised = KK_GarrisonHold.WeaponIsHighReady(body);
		}

		float resume = 0;
		if (pair.m_fResumeAt > now)
			resume = (pair.m_fResumeAt - now) / 1000;

		string threat = "no threat";
		vector known;
		if (ContactManeuverOn() && SquadThreat(known) && body)
		{
			float age = 0;
			if (m_fKnownThreatAt > 0)
				age = (now - m_fKnownThreatAt) / 1000;
			threat = string.Format(
				"threat %1m, known %2s",
				Math.Round(FlatDistance(body.GetOrigin(), known)),
				Math.Round(age * 10) * 0.1
			);
		}
		else if (ContactManeuverOn())
		{
			threat = "maneuver on, no threat";
		}

		string move = string.Format(
			"%1\ngoal %2m  speed %3  still %4s  order %5s  nudges %6",
			feet,
			Math.Round(dist),
			Math.Round(speed * 10) * 0.1,
			Math.Round(still * 10) * 0.1,
			Math.Round(ordered * 10) * 0.1,
			mover.m_iNudges
		);
		bool partial = body && KK_GarrisonHold.WeaponIsPartial(body);
		bool scramble = body && KK_GarrisonHold.IsCoverScramble(body);
		string bodyLine = string.Format(
			"stance %1  pin %2  sprint %3  raised %4  low %5  scramble %6  climb %7  door %8  plant %9",
			stance,
			Flag(pinned),
			Flag(sprint),
			Flag(raised),
			Flag(partial),
			Flag(scramble),
			Flag(KK_AgentMove.CrossingObstacle(agent)),
			Flag(m_mDoors.Contains(agent) && m_mDoors.Get(agent) != null),
			Flag(EngagePlantHolds(agent))
		);
		string fight = string.Format(
			"contact %1  pair %2  resume %3s  regroup %4  hold %5  arrived %6\n%7",
			Flag(SoldierContact(agent)),
			Flag(PairEngaging(pair)),
			Math.Round(resume * 10) * 0.1,
			Flag(pair.m_bRegroup),
			Flag(pair.m_bHolding || mover.m_bDeviationHold),
			Flag(mover.m_bArrived || pair.m_bArrived),
			threat
		);
		string stateLine = string.Format(
			"heal %1  prep %2  want %3  mesh %4  goalMesh %5  beh %6",
			Flag(KK_GarrisonHold.HealStillOpen(agent)),
			Flag(KK_GarrisonHold.HealPreparing(agent)),
			WantedSpeedName(body),
			Flag(body && OnNavmeshNear(body.GetOrigin())),
			Flag(hasGoal && OnNavmeshNear(goal)),
			BehaviorName(agent)
		);
		return move + "\n" + bodyLine + "\n" + stateLine + "\n" + fight;
	}

	protected string WantedSpeedName(IEntity body)
	{
		if (!body)
			return "none";

		AICharacterMovementComponent movement = AICharacterMovementComponent.Cast(
			body.FindComponent(AICharacterMovementComponent)
		);
		if (!movement)
			return "none";

		EMovementType wanted = movement.GetMovementTypeWanted();
		if (wanted == EMovementType.IDLE)
			return "idle";
		if (wanted == EMovementType.WALK)
			return "walk";
		if (wanted == EMovementType.RUN)
			return "run";
		if (wanted == EMovementType.SPRINT)
			return "sprint";

		return "other";
	}

	protected string BehaviorName(notnull AIAgent agent)
	{
		SCR_ChimeraAIAgent chimera = SCR_ChimeraAIAgent.Cast(agent);
		if (!chimera || !chimera.m_UtilityComponent)
			return "none";

		SCR_AIBehaviorBase current = chimera.m_UtilityComponent.m_CurrentBehavior;
		if (!current)
			return "none";

		return current.ClassName();
	}

	protected bool MovingIndividually(notnull AIAgent agent)
	{
		SCR_ChimeraAIAgent chimera = SCR_ChimeraAIAgent.Cast(agent);
		if (!chimera || !chimera.m_UtilityComponent)
			return false;

		return SCR_AIMoveIndividuallyBehavior.Cast(
			chimera.m_UtilityComponent.m_CurrentBehavior
		) != null;
	}

	protected string StanceName(notnull IEntity body)
	{
		CharacterControllerComponent controller = CharacterControllerComponent.Cast(
			body.FindComponent(CharacterControllerComponent)
		);
		if (!controller)
			return "none";

		if (controller.IsUnconscious())
			return "down";

		ECharacterStance stance = controller.GetStance();
		if (stance == ECharacterStance.PRONE)
			return "prone";
		if (stance == ECharacterStance.CROUCH)
			return "crouch";
		if (stance == ECharacterStance.STAND)
			return "stand";

		return "other";
	}

	protected string Flag(bool value)
	{
		if (value)
			return "yes";

		return "no";
	}

	// Jog keeps the rifle up. A lone pair on Bound uses this path too.
	// Each soldier steps from where he is. The pair lane is only the
	// spacing. A partner still far behind does not hold him or drop the rifle.
	protected void UpdateAdvance(float now)
	{
		// Leapfrog may have pinned a soldier who arrived ahead of his partner.
		// This path moves every soldier, so that pin has to come off.
		ReleaseSettled();
		NotePairResume(now);

		foreach (KK_AttackPair forming : m_aPairs)
			FormPair(forming, now);

		EMovementType speed = EMovementType.RUN;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair || !PairAlive(pair))
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent || !agent.GetControlledEntity() || IsReleased(agent))
					continue;

				UpdateAdvanceAgent(agent, pair, MoverFor(agent), speed, now);
			}
		}
	}

	protected void UpdateAdvanceAgent(
		notnull AIAgent agent,
		notnull KK_AttackPair pair,
		notnull KK_AttackMover mover,
		EMovementType speed,
		float now)
	{
		ReleaseCoverHold(agent);

		if (ServingTreatment(agent))
			return;

		if (HoldHealOrCover(agent, mover, now))
			return;

		// Only this pair. Another pair in the fight does not stop his step.
		// After his own fight he waits out the resume time before the step.
		if (PairEngaging(pair))
		{
			if (!HoldContactCover(agent, now))
				UseCoverHold(agent, now);
			return;
		}

		if (PairResumeWait(pair))
		{
			UseCoverHold(agent, now);
			return;
		}

		HoldContactCover(agent, now);
		DropPairCover(agent);

		if (pair.m_bRegroup)
			return;

		if (DeviationHolds(agent, mover))
			return;

		if (mover.m_bArrived)
		{
			LookAgentAlong(agent, AdvanceAxis(), SCAN_AHEAD);
			return;
		}

		if (HoldHealOrCover(agent, mover, now))
			return;

		// Engage owns his feet. Leave the step, pause, and stuck clock
		// where they were until the plant ends.
		if (EngagePlantHolds(agent))
		{
			HoldEngageMove(agent, mover, now);
			return;
		}

		if (!mover.m_bHasGoal)
		{
			StartAgentStep(agent, pair, mover, speed, now);
			return;
		}

		if (AgentReached(agent, mover))
		{
			if (mover.m_bFinal)
			{
				mover.m_bArrived = true;
				StopAdvanceAgent(agent);
				LookAgentAlong(agent, AdvanceAxis(), SCAN_AHEAD);
				return;
			}

			if (PauseMs() <= 0)
			{
				mover.m_iSide = -mover.m_iSide;
				if (mover.m_iSide == 0)
					mover.m_iSide = 1;
				StartAgentStep(agent, pair, mover, speed, now);
				return;
			}

			if (!mover.m_bPaused)
			{
				mover.m_bPaused = true;
				mover.m_fPauseSince = now;
				mover.m_iSide = -mover.m_iSide;
				if (mover.m_iSide == 0)
					mover.m_iSide = 1;
				StopAdvanceAgent(agent);
			}

			ScanAgent(agent, mover, now);

			if (now - mover.m_fPauseSince >= PauseMs())
			{
				mover.m_bPaused = false;
				mover.m_bHasGoal = false;
				StartAgentStep(agent, pair, mover, speed, now);
			}

			return;
		}

		MaintainAgent(agent, pair, mover, speed, now);
		KK_GarrisonHold.SnapAimPose(agent.GetControlledEntity(), vector.Zero);
	}

	protected KK_AttackMover MoverFor(notnull AIAgent agent)
	{
		if (m_mMovers.Contains(agent))
			return m_mMovers.Get(agent);

		KK_AttackMover mover = new KK_AttackMover();
		m_mMovers.Set(agent, mover);
		return mover;
	}

	protected void StartAgentStep(
		notnull AIAgent agent,
		notnull KK_AttackPair pair,
		notnull KK_AttackMover mover,
		EMovementType speed,
		float now)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return;

		if (HoldHealOrCover(agent, mover, now))
			return;

		if (mover.m_bDeviationHold)
		{
			if (BeyondHeld(body.GetOrigin()))
				return;

			mover.m_bDeviationHold = false;
		}

		KK_GarrisonHold.SetPinned(body, false);
		KK_GarrisonHold.SetReturnFire(agent, false);
		mover.m_bPaused = false;
		mover.m_bArrived = false;

		vector from = body.GetOrigin();
		mover.m_vGoal = PlanGoal(from, mover.m_fProgressBoost, pair.m_iIndex, body);
		// He is already on a step that is still short of the point. On the
		// point itself the lane stays, and the side slot is still ahead.
		if (!m_bLastPlanFinal && FlatDistance(from, mover.m_vGoal) <= STEP_REACH)
		{
			mover.m_fProgressBoost = mover.m_fProgressBoost + StepLength();
			mover.m_vGoal = PlanGoal(from, mover.m_fProgressBoost, pair.m_iIndex, body);
		}

		vector stepped = mover.m_vGoal;
		if (!ClampStep(from, stepped))
		{
			DeviationStop(agent, mover);
			return;
		}

		mover.m_vGoal = stepped;
		if (ContactManeuverOn() && !m_bAtPoint)
		{
			vector axis;
			vector right;
			if (BuildAxis(axis, right))
			{
				float widen = ContactFlank() / 6;
				if (widen < 1.5)
					widen = 1.5;
				if (widen > 6)
					widen = 6;

				float buddy = -widen;
				if (MemberSide(pair, agent) > 0)
					buddy = widen;

				mover.m_vGoal = mover.m_vGoal + (right * buddy);
				mover.m_vGoal[1] = stepped[1];

				vector threat;
				if (SquadThreat(threat))
					mover.m_vGoal = SnapManeuverCover(body, mover.m_vGoal, threat);

				if (SCR_BaseGameMode.KK_LogEnabled())
				{
					PrintFormat(
						"KK: Attack %1 pair %2 contact step flank %3 leash %4 goal %5",
						SoldierName(agent),
						pair.m_iIndex,
						ContactFlank(),
						ContactLeash(),
						mover.m_vGoal
					);
				}
			}
		}

		mover.m_bFinal = m_bLastPlanFinal;

		mover.m_bHasGoal = true;
		mover.m_fStillSince = now;
		mover.m_vStillPosition = from;
		mover.m_fBestGoalDist = FlatDistance(from, mover.m_vGoal);
		mover.m_fBestPathDist = -1;
		mover.m_iNudges = 0;
		SetCrouch(agent, false);
		speed = DynamicAttackSpeed(agent, speed, mover.m_vGoal, now, false);
		IssueAgent(agent, pair, mover, speed, now);
	}

	protected void MaintainAgent(
		notnull AIAgent agent,
		notnull KK_AttackPair pair,
		notnull KK_AttackMover mover,
		EMovementType speed,
		float now)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return;

		if (DeviationHolds(agent, mover))
			return;

		if (HoldHealOrCover(agent, mover, now))
			return;

		if (SteerByPassage(agent, speed, now))
			return;

		if (EngagePlantHolds(agent))
		{
			HoldEngageMove(agent, mover, now);
			return;
		}

		if (AgentDoor(agent, mover.m_vGoal))
		{
			// The door is asked. While he is walking up to it, that is not
			// a stall. Standing in the frame used to reset this clock
			// forever, so the step never came back.
			if (FlatSpeed(agent) > 0.35)
			{
				mover.m_sFeet = "door, walking up";
				mover.m_fStillSince = now;
				return;
			}

			mover.m_sFeet = "door, standing in the frame";
		}

		speed = DynamicAttackSpeed(agent, speed, mover.m_vGoal, now, false);

		vector origin = body.GetOrigin();
		float goalDist = FlatDistance(origin, mover.m_vGoal);
		if (mover.m_fBestGoalDist < 0)
			mover.m_fBestGoalDist = goalDist;

		vector pathGoal = mover.m_vGoal;
		vector axis;
		vector right;
		if (BuildAxis(axis, right))
			pathGoal = mover.m_vGoal + (right * MemberSide(pair, agent));

		float pathLeft;
		float nextBest;
		bool pathProgressed;
		bool havePath = KK_AgentMove.NotePathProgress(
			agent,
			pathGoal,
			mover.m_fBestPathDist,
			1.2,
			pathLeft,
			nextBest,
			pathProgressed
		);
		if (havePath)
		{
			mover.m_fBestPathDist = nextBest;
			if (goalDist < mover.m_fBestGoalDist)
				mover.m_fBestGoalDist = goalDist;
		}

		// With a path, progress is the route getting shorter. The straight
		// line is only the fallback before that path is published.
		bool closer = !havePath && goalDist < mover.m_fBestGoalDist - 1.2;

		// A climb is slow, and a high wall holds him on top. That is not a stall.
		if (KK_AgentMove.CrossingObstacle(agent))
		{
			mover.m_sFeet = "climbing, not a stall";
			mover.m_vStillPosition = origin;
			mover.m_fStillSince = now;
		}
		else if (closer || pathProgressed)
		{
			mover.m_sFeet = "moving";
			if (closer)
				mover.m_fBestGoalDist = goalDist;
			mover.m_vStillPosition = origin;
			mover.m_fStillSince = now;
		}
		else if (
			mover.m_fStillSince > 0 &&
			now - mover.m_fStillSince >= STUCK_MS
		)
		{
			mover.m_sFeet = "stuck, nudging the step";
			NudgeAgent(agent, pair, mover, speed, now);
			return;
		}

		// The step is on the books and he is standing. Reissuing inside a
		// few hundred milliseconds cancels the path the base AI just asked
		// for. Wait out the reissue interval, and only then move the goal.
		bool standing = !KK_AgentMove.CrossingObstacle(agent) && FlatSpeed(agent) <= 0.35;
		if (
			standing &&
			mover.m_fStillSince > 0 &&
			now - mover.m_fStillSince >= STAND_NUDGE_MS
		)
		{
			mover.m_sFeet = "stood still, nudging the step";
			NudgeAgent(agent, pair, mover, speed, now);
			return;
		}

		bool wasBoundSprint = KK_GarrisonHold.IsBoundSprint(agent);
		bool wasCoverScramble = KK_GarrisonHold.IsCoverScramble(body);
		bool sprintFlipped = (wasBoundSprint || wasCoverScramble) && speed != EMovementType.SPRINT;
		bool needsReissue = standing || !MovingIndividually(agent) || sprintFlipped;
		if (needsReissue && (sprintFlipped || now - mover.m_fLastOrderAt >= KK_AgentMove.REISSUE_INTERVAL_MS))
		{
			mover.m_sFeet = "reissuing the step";
			IEntity stood = agent.GetControlledEntity();
			vector around;
			if (
				standing &&
				stood &&
				!OnNavmeshNear(mover.m_vGoal) &&
				AroundRocks(stood, mover.m_vGoal, around)
			)
			{
				mover.m_vGoal = around;
				mover.m_fBestGoalDist = FlatDistance(origin, mover.m_vGoal);
				mover.m_fBestPathDist = -1;
				mover.m_sFeet = "step was in the rocks, moved onto the mesh";
			}

			IssueAgent(agent, pair, mover, speed, now);
		}
		else
		{
			if (mover.m_sFeet == "")
				mover.m_sFeet = "step is current";
			if (speed != EMovementType.SPRINT)
			{
				KK_GarrisonHold.SetBoundSprint(agent, false);
				KK_GarrisonHold.SetCoverScramble(body, false);
			}
			KK_AgentMove.SetWantedSpeed(agent, speed);
			if (EngagePlantHolds(agent))
			{
				HoldEngageMove(agent, mover, now);
				return;
			}
			if (speed == EMovementType.RUN || speed == EMovementType.WALK)
				FreeAdvanceFeet(agent);
			ApplyWeaponForSpeed(agent, speed);
			if (speed == EMovementType.SPRINT && KK_GarrisonHold.IsBoundSprint(agent))
			{
				if (!KK_AgentMove.CrossingObstacle(agent))
				{
					KK_GarrisonHold.ReleaseCombatAim(agent);
					KK_GarrisonHold.FaceBoundSprint(body);
				}
			}
		}
	}

	protected void NudgeAgent(
		notnull AIAgent agent,
		notnull KK_AttackPair pair,
		notnull KK_AttackMover mover,
		EMovementType speed,
		float now)
	{
		if (PassageSteering(agent))
			return;

		mover.m_iNudges++;
		mover.m_fStillSince = now;

		if (mover.m_iNudges >= 2)
		{
			mover.m_fProgressBoost = mover.m_fProgressBoost + StepLength();
			mover.m_bHasGoal = false;
			mover.m_iNudges = 0;

			if (SCR_BaseGameMode.KK_LogEnabled())
			{
				PrintFormat(
					"KK: Attack %1 pair %2 skipped a stuck step at %3 (%4)",
					SoldierName(agent),
					pair.m_iIndex,
					agent.GetControlledEntity().GetOrigin(),
					mover.m_sFeet
				);
			}

			return;
		}

		if (SCR_BaseGameMode.KK_LogEnabled())
		{
			PrintFormat(
				"KK: Attack %1 pair %2 nudge %3 at %4 (%5)",
				SoldierName(agent),
				pair.m_iIndex,
				mover.m_iNudges,
				agent.GetControlledEntity().GetOrigin(),
				mover.m_sFeet
			);
		}

		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
			return;

		float side = 4;
		if (Math.Mod(mover.m_iNudges, 2) == 0)
			side = -4;

		IEntity body = agent.GetControlledEntity();
		vector detour;
		if (
			body &&
			m_Pathfinding &&
			m_Pathfinding.GetClosestPositionOnNavmesh(
				body.GetOrigin() - (axis * 3.0) + (right * (side * 1.5)),
				Vector(3, 3, 3),
				detour
			) &&
			FlatDistance(body.GetOrigin(), detour) > 1.5
		)
		{
			mover.m_vGoal = detour;
		}
		else
		{
			mover.m_vGoal = KeepForward(
				body,
				mover.m_vGoal + (right * side),
				axis
			);
		}

		if (body)
		{
			mover.m_fBestGoalDist = FlatDistance(body.GetOrigin(), mover.m_vGoal);
			mover.m_fBestPathDist = -1;
		}

		IssueAgent(agent, pair, mover, speed, now);
	}

	protected void IssueAgent(
		notnull AIAgent agent,
		notnull KK_AttackPair pair,
		notnull KK_AttackMover mover,
		EMovementType speed,
		float now)
	{
		if (!agent.GetControlledEntity() || IsReleased(agent) || AtPointCover(agent))
		{
			mover.m_sFeet = "issue skipped, released or on the point";
			return;
		}

		if (ServingTreatment(agent))
		{
			mover.m_sFeet = "issue skipped, treatment";
			return;
		}

		if (HoldHealOrCover(agent, mover, now))
			return;

		if (SteerByPassage(agent, speed, now))
		{
			mover.m_sFeet = "passage";
			return;
		}

		if (KK_AgentMove.CrossingObstacle(agent))
		{
			mover.m_sFeet = "issue skipped, climbing";
			return;
		}

		vector axis;
		vector right;
		BuildAxis(axis, right);

		// Above attack, avoid, retreat, and danger. CRX and Reaper reuse
		// those bands for a leftover target, and the plain move loses.
		float priority = KK_AgentMove.EnterBuildingPriorityLevel();
		if (IsTakeCover() && speed == EMovementType.SPRINT)
			priority = KK_AgentMove.SprintPriorityLevel();
		else if (IsTakeCover())
			priority = KK_AgentMove.AbsolutePriorityLevel();

		vector goal = mover.m_vGoal + (right * MemberSide(pair, agent));
		IEntity body = agent.GetControlledEntity();
		bool wasSprinting = KK_GarrisonHold.IsBoundSprint(agent) || KK_GarrisonHold.IsCoverScramble(body);
		if (speed != EMovementType.SPRINT)
		{
			// Clear sprint flags before Issue so SyncFeet writes the non-sprint
			// wanted speed immediately instead of holding SPRINT.
			KK_GarrisonHold.SetBoundSprint(agent, false);
			KK_GarrisonHold.SetCoverScramble(body, false);
		}
		// Clear the enemy move before the sprint speed, or this step
		// runs along the facing instead of the lane.
		if (speed == EMovementType.SPRINT)
			KK_GarrisonHold.ReleaseCombatAim(agent);

		if (
			!KK_AgentMove.Issue(
				this,
				m_Group,
				agent,
				goal,
				m_mSoloHandlers,
				priority,
				speed
			) ||
			EngagePlantHolds(agent)
		)
		{
			if (EngagePlantHolds(agent))
				HoldEngageMove(agent, mover, now);
			return;
		}
		SetCrouch(agent, false);
		// A sprint already locks the combat steer. A jog does not, and the
		// last fight keeps walking him, or holding him, off this step.
		// Stand him before raising the rifle, since stance changes lower it.
		if (speed == EMovementType.RUN || speed == EMovementType.WALK)
			FreeAdvanceFeet(agent);
		if (wasSprinting && speed != EMovementType.SPRINT)
			KK_GarrisonHold.RaiseAfterSprint(agent);
		ApplyWeaponForSpeed(agent, speed);
		if (speed == EMovementType.SPRINT)
		{
			ReleaseSprintLook(agent);
			KK_GarrisonHold.SetBoundSprintGoal(body, goal);
			KK_GarrisonHold.FaceBoundSprint(body);
		}
		mover.m_fLastOrderAt = now;
	}

	// The step is the move. Stand him, give the speed back, and keep the
	// combat steer from replacing the jog. A prone plant never rises
	// through SetCrouch, which only tracks crouch against stand.
	protected void FreeAdvanceFeet(notnull AIAgent agent)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body || KK_GarrisonHold.HealHolding(agent))
			return;

		SetContactStance(agent, ECharacterStance.STAND);
		KK_GarrisonHold.SetPinned(body, false);
		KK_GarrisonHold.ReleaseEngageFeet(agent);
		KK_GarrisonHold.ReleaseHealHold(body);
		KK_GarrisonHold.ReleaseCombatAim(agent);
		KK_GarrisonHold.LockSprintMove(body, true);
	}

	// Crouch first. The stance change puts the rifle down, so the raise
	// goes out after it. A partner who has not arrived does not take part.
	protected void StopAdvanceAgent(notnull AIAgent agent)
	{
		if (IsReleased(agent) || AtPointCover(agent))
			return;

		CancelAgent(agent);
		KK_GarrisonHold.BrakeToZero(agent.GetControlledEntity());
		KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
		if (agent.GetControlledEntity())
			KK_GarrisonHold.LockSprintMove(agent.GetControlledEntity(), false);
		SetCrouch(agent, true);
		ApplyWeaponForSpeed(agent, EMovementType.IDLE);
		if (!KK_GarrisonHold.HealHolding(agent))
			KK_GarrisonHold.RaiseAfterSprint(agent);
	}

	protected bool AgentReached(notnull AIAgent agent, notnull KK_AttackMover mover)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return false;

		// Still on the obstacle. The flat distance already says he
		// is at the slot, and stopping here ends the climb.
		if (KK_AgentMove.CrossingObstacle(agent))
			return false;

		KK_AttackPair pair = PairOf(agent);
		if (!pair)
			return FlatDistance(body.GetOrigin(), mover.m_vGoal) <= STEP_REACH;

		return CloseToOwnSlot(agent, pair);
	}

	protected bool AgentDoor(notnull AIAgent agent, vector goal)
	{
		if (!agent.GetControlledEntity() || IsReleased(agent) || AtPointCover(agent))
			return false;

		if (PassageHandlesDoors())
			return PassageDoorWait(agent);

		IEntity door;
		if (m_mDoors.Contains(agent))
			door = m_mDoors.Get(agent);

		bool waiting = KK_DoorAssist.Handle(agent, goal, door);
		m_mDoors.Set(agent, door);
		if (!waiting)
			return false;

		KK_AgentMove.SetWantedSpeed(agent, EMovementType.WALK);
		ApplyWeaponForSpeed(agent, EMovementType.WALK);
		return true;
	}

	// A cover run still has to open a closed door on the way to the spot.
	protected bool OpenCoverDoor(notnull AIAgent agent, vector spot)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return false;

		if (PassageHandlesDoors())
		{
			if (!PassageDoorWait(agent))
				return false;

			KK_GarrisonHold.SetCoverScramble(body, false);
			KK_GarrisonHold.SetCoverSnap(body, false);
			KK_GarrisonHold.SetBoundSprint(body, false);
			KK_GarrisonHold.LockSprintMove(body, false);
			KK_GarrisonHold.SetCoverApproach(body, true);
			return true;
		}

		IEntity door;
		if (m_mDoors.Contains(agent))
			door = m_mDoors.Get(agent);

		bool waiting = KK_DoorAssist.Handle(agent, spot, door);
		m_mDoors.Set(agent, door);
		if (!waiting)
			return false;

		KK_GarrisonHold.SetCoverScramble(body, false);
		KK_GarrisonHold.SetCoverSnap(body, false);
		KK_GarrisonHold.SetBoundSprint(body, false);
		KK_GarrisonHold.LockSprintMove(body, false);
		KK_GarrisonHold.SetCoverApproach(body, true);
		KK_AgentMove.SetWantedSpeed(agent, EMovementType.WALK);
		ApplyWeaponForSpeed(agent, EMovementType.WALK);
		return true;
	}

	protected void ScanAgent(
		notnull AIAgent agent,
		notnull KK_AttackMover mover,
		float now)
	{
		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
			return;

		vector direction = axis;
		if (now - mover.m_fPauseSince >= 1000)
		{
			direction = (axis * 0.75) + (right * (0.65 * mover.m_iSide));
			if (direction.Length() > 0.01)
				direction.Normalize();
		}

		LookAgentAlong(agent, direction, SCAN_ASIDE);
	}

	protected vector AdvanceAxis()
	{
		vector axis;
		vector right;
		BuildAxis(axis, right);
		return axis;
	}

	protected float MemberSide(notnull KK_AttackPair pair, AIAgent agent)
	{
		for (int slot = 0; slot < pair.m_aAgents.Count(); slot++)
		{
			if (pair.m_aAgents[slot] != agent)
				continue;

			if (slot == 1)
				return 1.5;

			return -1.5;
		}

		return -1.5;
	}

	protected void UpdateBound(float now)
	{
		NotePairResume(now);

		if (!RunnerIsLive())
		{
			int next = NextBoundRunner(m_iRunner);
			if (next >= 0)
				m_iRunner = next;
		}

		// Every pair is engaging. Nobody bounds until one of them is clear.
		if (EngagingPairsHold(now))
		{
			m_bLoggedGap = false;
			return;
		}

		m_bLoggedAllEngaging = false;

		// The runner is already as far ahead as the gap allows. A pair
		// still short of that line takes the bound. If none is, they wait.
		if (!IsTakeCover() && PairBeyondHeld(PairAt(m_iRunner)))
		{
			int closer = NextFreeRunner(m_iRunner);
			if (closer >= 0)
				m_iRunner = closer;
			else
			{
				if (!m_bLoggedGap && SCR_BaseGameMode.KK_LogEnabled())
					PrintFormat("KK: Attack gap hold, runner pair %1 is at the cap", m_iRunner);

				m_bLoggedGap = true;
				HoldGap(now);
				return;
			}
		}

		m_bLoggedGap = false;

		if (!RunnerIsLive())
			return;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair || !PairAlive(pair))
				continue;

			if (pair.m_iIndex == m_iRunner)
				continue;

			if (!IsTakeCover() && PairEngaging(pair))
			{
				HoldEngagingPair(pair, now);
				continue;
			}

			if (!IsTakeCover() && PairResumeWait(pair))
			{
				HoldResumePair(pair, now);
				continue;
			}

			if (!IsTakeCover())
				ReleaseEngagingPair(pair, now);

			if (FormPair(pair, now))
				continue;

			if (IsTakeCover())
			{
				CoverHold(pair, now);
				continue;
			}

			HoldForOverwatch(pair, now);
			LookDownLane(pair);
		}

		KK_AttackPair runner = PairAt(m_iRunner);
		if (!runner)
			return;

		if (!IsTakeCover() && PairEngaging(runner))
		{
			HoldEngagingPair(runner, now);
			return;
		}

		if (!IsTakeCover() && PairResumeWait(runner))
		{
			HoldResumePair(runner, now);
			return;
		}

		if (!IsTakeCover())
			ReleaseEngagingPair(runner, now);

		if (FormPair(runner, now))
			return;

		// Same hold a lone pair uses. Several pairs wait it out together,
		// then the next pair sprints.
		if (IsTakeCover() && runner.m_bPaused)
		{
			if (HoldEngagePair(runner, now) || now - runner.m_fPauseSince < PauseMs())
			{
				CoverHold(runner, now);
				return;
			}

			runner.m_bPaused = false;
			int nextRunner = NextBoundRunner(m_iRunner);
			if (nextRunner >= 0)
			{
				m_iRunner = nextRunner;
				KK_AttackPair nextPair = PairAt(m_iRunner);
				if (nextPair)
					StartStep(nextPair, EMovementType.SPRINT, now);
			}

			return;
		}

		// A plant is not the end of this bound, and it does not start the next.
		if (!PairEngagePlant(runner) && (!runner.m_bHasGoal || runner.m_bHolding || runner.m_bArrived))
			StartStep(runner, EMovementType.SPRINT, now);

		// One man stopped, and the handoff time, is enough. His partner
		// still on the way does not keep the waiting pair planted.
		if (CoverReady(runner, now))
		{
			ForgetPairSettled(runner);
			if (IsTakeCover())
				CoverHold(runner, now);
			else
				HoldForOverwatch(runner, now);

			bool holdForPause = IsTakeCover() && FightersArrived(runner);
			if (holdForPause && PauseMs() > 0)
			{
				runner.m_fPauseSince = now;
				runner.m_bPaused = true;
				return;
			}

			int next = NextBoundRunner(m_iRunner);
			if (next >= 0)
			{
				m_iRunner = next;
				KK_AttackPair nextPair = PairAt(m_iRunner);
				if (nextPair)
					StartStep(nextPair, EMovementType.SPRINT, now);
			}

			return;
		}

		SettleArrivedMembers(runner, now);
		RunLooseMembers(runner, EMovementType.SPRINT, now);
	}

	// One pair has nobody to leapfrog with. He sprints one bound, then holds
	// there. The normal attack aims and shoots from that hold when it
	// already has an enemy. Then he sprints the next bound.
	protected void UpdateSoloBound(float now)
	{
		KK_AttackPair pair = null;

		foreach (KK_AttackPair candidate : m_aPairs)
		{
			if (!candidate || !PairAlive(candidate))
				continue;

			if (PairAtTarget(candidate))
				continue;

			pair = candidate;
			break;
		}

		if (!pair)
			return;

		NotePairResume(now);

		if (PairEngaging(pair))
		{
			HoldEngagingPair(pair, now);
			return;
		}

		if (PairResumeWait(pair))
		{
			HoldResumePair(pair, now);
			return;
		}

		ReleaseEngagingPair(pair, now);
		if (FormPair(pair, now))
			return;

		if (pair.m_bArrived)
		{
			CoverHold(pair, now);
			return;
		}

		if (pair.m_bPaused)
		{
			if (HoldEngagePair(pair, now) || now - pair.m_fPauseSince < PauseMs())
			{
				CoverHold(pair, now);
				return;
			}

			pair.m_bPaused = false;
			StartStep(pair, EMovementType.SPRINT, now);
			return;
		}

		// A plant is not the end of this bound, and it does not start the next.
		if (!PairEngagePlant(pair) && (!pair.m_bHasGoal || pair.m_bHolding))
			StartStep(pair, EMovementType.SPRINT, now);

		// Same handoff as several pairs. One man at his own step does not
		// wait until his partner is standing next to him.
		if (CoverReady(pair, now))
		{
			ForgetPairSettled(pair);
			if (MembersFinished(pair))
			{
				pair.m_bArrived = true;
				CoverHold(pair, now);
				return;
			}

			if (PauseMs() <= 0)
			{
				StartStep(pair, EMovementType.SPRINT, now);
				return;
			}

			pair.m_fPauseSince = now;
			CoverHold(pair, now);
			pair.m_bPaused = true;
			return;
		}

		SettleArrivedMembers(pair, now);
		RunLooseMembers(pair, EMovementType.SPRINT, now);
	}

	// Whoever has not planted yet keeps his own sprint. A man already
	// holding his step is left on that hold, rifle up.
	protected void RunLooseMembers(
		notnull KK_AttackPair pair,
		EMovementType speed,
		float now)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity() || IsReleased(agent) || AtPointCover(agent))
				continue;

			if (ServingTreatment(agent))
				continue;

			if (HoldHealOrCover(agent, MoverFor(agent), now))
				continue;

			if (m_mSettledAt.Contains(agent))
				continue;

			KK_AttackMover mover = MoverFor(agent);
			if (!mover.m_bHasGoal)
			{
				StartAgentStep(agent, pair, mover, speed, now);
				continue;
			}

			MaintainAgent(agent, pair, mover, speed, now);
			KK_GarrisonHold.SnapAimPose(agent.GetControlledEntity(), vector.Zero);
		}
	}

	protected void StartStep(
		notnull KK_AttackPair pair,
		EMovementType speed,
		float now)
	{
		ForgetPairSettled(pair);
		pair.m_bHolding = false;
		pair.m_bPaused = false;
		pair.m_bArrived = false;
		SetPairPinned(pair, false);
		pair.m_bHasGoal = true;
		pair.m_fStillSince = now;
		pair.m_vStillPosition = PairCenter(pair);
		pair.m_iNudges = 0;
		pair.m_fFirstStopAt = 0;
		pair.m_fRifleAt = 0;
		SetPairCrouch(pair, false);
		// The step does not shoot. A sprint lowers the rifle. The contact
		// shot from the hold has to drop here, or the aim stays on him.
		ClearHoldFight(pair);

		// Each man steps from where he is. The pair center was parking the
		// man already ahead until his partner walked up to him.
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity() || IsReleased(agent) || AtPointCover(agent))
				continue;

			StartAgentStep(agent, pair, MoverFor(agent), speed, now);
		}

		pair.m_fLastOrderAt = now;

		if (SCR_BaseGameMode.KK_LogEnabled())
		{
			PrintFormat(
				"KK: Attack pair %1 stepping",
				pair.m_iIndex
			);
		}
	}

	protected void BeginHold(notnull KK_AttackPair pair)
	{
		if (pair.m_bHolding)
			return;

		pair.m_bHolding = true;
		pair.m_bPaused = false;
		pair.m_bHasGoal = false;
		StopPair(pair);

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat("KK: Attack pair %1 holding overwatch", pair.m_iIndex);
	}

	// Bound overwatch. The sprint left the rifle down. Crouch first, then
	// raise, and raise again if that crouch cancelled it.
	protected void HoldForOverwatch(notnull KK_AttackPair pair, float now)
	{
		foreach (AIAgent agent : pair.m_aAgents)
			KK_GarrisonHold.SetCoverApproach(agent, false);

		if (!pair.m_bHolding)
		{
			BeginHold(pair);
			pair.m_fRifleAt = now;
			return;
		}

		if (now - pair.m_fRifleAt < OVERWATCH_RAISE_MS)
			return;

		bool asked = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || IsReleased(agent) || KK_GarrisonHold.IsBoundSprint(agent))
				continue;

			if (HoldHealOrCover(agent, MoverFor(agent), now))
				continue;

			IEntity body = agent.GetControlledEntity();
			if (!body || KK_GarrisonHold.WeaponIsRaised(body))
				continue;

			KK_GarrisonHold.RaiseAfterSprint(agent);
			asked = true;
		}

		if (asked)
			pair.m_fRifleAt = now;
	}

	protected void MaintainMove(
		notnull KK_AttackPair pair,
		EMovementType speed,
		float now)
	{
		if (HoldEngagePair(pair, now))
			return;

		if (UpdateDoors(pair))
		{
			pair.m_fStillSince = now;
			return;
		}

		if (PairPassageSteering(pair))
		{
			pair.m_fStillSince = now;
			IssuePair(pair, speed, now);
			return;
		}

		vector center = PairCenter(pair);
		// A climb is slow, and a high wall holds him on top. That is not a stall.
		if (PairCrossing(pair))
		{
			pair.m_vStillPosition = center;
			pair.m_fStillSince = now;
		}
		else if (FlatDistance(center, pair.m_vStillPosition) > 0.45)
		{
			pair.m_vStillPosition = center;
			pair.m_fStillSince = now;
		}
		else if (
			pair.m_fStillSince > 0 &&
			now - pair.m_fStillSince >= STUCK_MS
		)
		{
			Nudge(pair, speed, now);
			return;
		}

		if (now - pair.m_fLastOrderAt >= KK_AgentMove.REISSUE_INTERVAL_MS)
			IssuePair(pair, speed, now);
		else
			SetPairSpeed(pair, speed, now);
	}

	protected void Nudge(
		notnull KK_AttackPair pair,
		EMovementType speed,
		float now)
	{
		pair.m_iNudges++;
		pair.m_fStillSince = now;

		if (pair.m_iNudges >= 3)
		{
			pair.m_fProgressBoost = pair.m_fProgressBoost + StepLength();
			pair.m_bHasGoal = false;
			pair.m_iNudges = 0;

			if (SCR_BaseGameMode.KK_LogEnabled())
			{
				PrintFormat(
					"KK: Attack pair %1 skipped a stuck bound at %2",
					pair.m_iIndex,
					PairCenter(pair)
				);
			}

			return;
		}

		if (SCR_BaseGameMode.KK_LogEnabled())
		{
			PrintFormat(
				"KK: Attack pair %1 nudge %2 at %3",
				pair.m_iIndex,
				pair.m_iNudges,
				PairCenter(pair)
			);
		}

		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
			return;

		float side = 4;
		if (Math.Mod(pair.m_iNudges, 2) == 0)
			side = -4;

		pair.m_vGoal = KeepForward(
			PairBody(pair),
			pair.m_vGoal + (right * side),
			axis
		);
		IssuePair(pair, speed, now);
	}

	protected vector NextGoal(notnull KK_AttackPair pair)
	{
		return PlanGoal(
			PairCenter(pair),
			pair.m_fProgressBoost,
			pair.m_iIndex,
			PairBody(pair)
		);
	}

	// from is this soldier, or the pair center when the pair still moves
	// as one. The lane stays with the pair. Progress does not.
	protected vector PlanGoal(
		vector from,
		float progressBoost,
		int laneIndex,
		IEntity body)
	{
		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
		{
			m_bLastPlanFinal = true;
			return m_vTarget;
		}

		float progress = vector.Dot(from - m_vOrigin, axis);
		progress = progress + progressBoost;
		float total = vector.Dot(m_vTarget - m_vOrigin, axis);
		float next = progress + StepLength();

		// The last step keeps the lane. Folding every pair onto the point
		// stacked the squad, and the flat finish radius then called a man
		// still on his lane short of the order.
		bool finalStep = next >= total - 1;
		vector goal = m_vOrigin + (axis * next) + LaneOffset(laneIndex, right);
		if (finalStep)
			goal = m_vTarget + LaneOffset(laneIndex, right);

		m_bLastPlanFinal = finalStep;
		goal[1] = from[1];
		goal = SteerContact(from, goal, axis, right, laneIndex);
		goal = PreferCover(goal, axis, right);
		return KeepForward(body, goal, axis);
	}

	// On contact, free pairs step wide of the push and toward the enemy,
	// and they do not walk past him. The leash keeps that off the line.
	protected vector SteerContact(
		vector from,
		vector goal,
		vector axis,
		vector right,
		int laneIndex)
	{
		if (m_bAtPoint || !ContactManeuverOn())
			return goal;

		vector threat;
		if (!SquadThreat(threat))
			return goal;

		float along = vector.Dot(goal - m_vOrigin, axis);
		float side = vector.Dot(goal - m_vOrigin, right);
		float here = vector.Dot(from - m_vOrigin, axis);

		float sign = 1;
		if (Math.Mod(laneIndex, 2) == 0)
			sign = -1;

		int band = laneIndex / 2 + 1;
		float want = sign * ContactFlank() * band;
		if (Math.AbsFloat(side) < Math.AbsFloat(want))
			side = want;

		float threatSide = vector.Dot(threat - m_vOrigin, right);
		side = side + (threatSide * 0.35);

		float leash = ContactLeash();
		if (side > leash)
			side = leash;
		if (side < -leash)
			side = -leash;

		float threatAlong = vector.Dot(threat - m_vOrigin, axis);
		float stopAt = threatAlong - Math.Max(CloseRange() + 11, 20);
		if (along > stopAt)
			along = stopAt;
		if (along < here)
			along = here;

		vector steered = m_vOrigin + (axis * along) + (right * side);
		steered[1] = goal[1];
		return steered;
	}

	protected bool ContactManeuverOn()
	{
		return m_AttackWaypoint && m_AttackWaypoint.GetContactManeuver();
	}

	protected float ContactFlank()
	{
		if (!m_AttackWaypoint)
			return 18;

		return m_AttackWaypoint.GetContactFlank();
	}

	protected float ContactLeash()
	{
		if (!m_AttackWaypoint)
			return 40;

		return m_AttackWaypoint.GetContactLeash();
	}

	// A man he can see now, or the last place one was known inside the memory.
	protected bool SquadThreat(out vector threat)
	{
		threat = vector.Zero;
		vector sum = vector.Zero;
		int count = 0;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent)
					continue;

				IEntity body = agent.GetControlledEntity();
				vector seen;
				if (!body || !ContactThreat(body, seen))
					continue;

				sum = sum + seen;
				count++;
			}
		}

		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();

		if (count > 0)
		{
			m_vKnownThreat = sum / count;
			m_fKnownThreatAt = now;
			m_bKnownThreat = true;
			threat = m_vKnownThreat;
			if (
				SCR_BaseGameMode.KK_LogEnabled() &&
				(
					!m_bThreatLogged ||
					FlatDistance(m_vLoggedThreat, threat) >= 12
				)
			)
			{
				m_bThreatLogged = true;
				m_vLoggedThreat = threat;
				PrintFormat(
					"KK: Attack threat known at %1 from %2",
					threat,
					count
				);
			}
			return true;
		}

		if (!m_bKnownThreat || !m_AttackWaypoint)
			return false;

		float memory = m_AttackWaypoint.GetContactMemory() * 1000;
		if (memory <= 0 || now - m_fKnownThreatAt > memory)
		{
			if (m_bThreatLogged && SCR_BaseGameMode.KK_LogEnabled())
				Print("KK: Attack threat memory expired");

			m_bThreatLogged = false;
			return false;
		}

		threat = m_vKnownThreat;
		return true;
	}

	// A goal on the near lip is inside the wall, so the climb drops him
	// back. How far along the climb he is comes from the command state.
	// A push back through the wall is dropped, so the far side does not
	// send him home.
	protected vector KeepForward(
		IEntity body,
		vector goal,
		vector axis)
	{
		vector adjusted = KK_AgentMove.PastObstacle(
			m_Group,
			body,
			goal
		);

		float goalAlong = vector.Dot(goal - m_vOrigin, axis);
		float adjustedAlong = vector.Dot(adjusted - m_vOrigin, axis);
		// A shorter point is the near side of a climb, and the far side is
		// the one he was given. An off-mesh point in the rocks is not a
		// climb. Pull that one onto ground he can actually path to.
		if (adjustedAlong + 0.75 < goalAlong)
		{
			if (OnNavmeshNear(goal))
				return goal;

			vector around;
			if (body && AroundRocks(body, goal, around))
				return around;

			return goal;
		}

		return adjusted;
	}

	// True when this point is already on the mesh, not merely near a search
	// that failed and handed the same point back.
	protected bool OnNavmeshNear(vector position)
	{
		if (!m_Pathfinding)
			return true;

		vector corrected;
		if (!m_Pathfinding.GetClosestPositionOnNavmesh(
			position,
			Vector(3, 4, 3),
			corrected
		))
		{
			return false;
		}

		return FlatDistance(position, corrected) <= 4;
	}

	// Farthest walkable point between him and a goal the mesh does not have.
	// Samples step back toward him and out to either side, so a rock face
	// does not keep the order inside the stone.
	protected bool AroundRocks(notnull IEntity body, vector goal, out vector landed)
	{
		landed = goal;
		if (!m_Pathfinding)
			return false;

		vector origin = body.GetOrigin();
		vector flat = goal - origin;
		flat[1] = 0;
		float distance = flat.Length();
		if (distance < 6)
			return false;

		flat = flat / distance;
		vector side = Vector(-flat[2], 0, flat[0]);
		float bestAhead = 6;
		bool found = false;

		for (float back = 0; back <= distance - 6; back = back + 4)
		{
			vector base = goal - (flat * back);
			base[1] = origin[1];

			for (int lane = -2; lane <= 2; lane++)
			{
				vector sample = base + (side * (8 * lane));
				sample[1] = origin[1];
				vector corrected;
				if (!m_Pathfinding.GetClosestPositionOnNavmesh(
					sample,
					Vector(4, 4, 4),
					corrected
				))
				{
					continue;
				}

				if (FlatDistance(sample, corrected) > 5)
					continue;

				float ahead = vector.Dot(corrected - origin, flat);
				if (ahead < bestAhead)
					continue;

				bestAhead = ahead;
				landed = corrected;
				found = true;
			}

			// The first ring that has ground is the one closest to the goal.
			if (found)
				return true;
		}

		return false;
	}

	protected IEntity PairBody(notnull KK_AttackPair pair)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent)
				continue;

			IEntity body = agent.GetControlledEntity();
			if (body)
				return body;
		}

		return null;
	}

	protected bool PairCrossing(notnull KK_AttackPair pair)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (agent && KK_AgentMove.CrossingObstacle(agent))
				return true;
		}

		return false;
	}

	protected vector LaneOffset(int pairIndex, vector right)
	{
		int band = pairIndex / 2 + 1;
		float sign = 1;
		if (Math.Mod(pairIndex, 2) == 0)
			sign = -1;

		return right * (LaneSpacing() * band * sign);
	}

	// Where this man stands when the push is over. The pair lane, then his
	// own side of that pair, so two men do not share the point.
	protected vector LaneDestination(notnull KK_AttackPair pair, AIAgent agent)
	{
		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
			return OnNavmesh(m_vTarget);

		vector goal = m_vTarget + LaneOffset(pair.m_iIndex, right);
		if (agent)
			goal = goal + (right * MemberSide(pair, agent));

		goal[1] = m_vTarget[1];
		return OnNavmesh(goal);
	}

	// A wall within a step of this lane. The search stays on the lane.
	// Pulling a far lane back onto the point is what stacked the squad.
	protected vector PreferCover(
		vector goal,
		vector axis,
		vector right)
	{
		vector best = OnNavmesh(goal);
		float bestHit = 99;
		bool found = false;

		array<vector> candidates = {};
		candidates.Insert(goal);
		candidates.Insert(goal + (right * 3));
		candidates.Insert(goal - (right * 3));
		candidates.Insert(goal + (axis * 3));

		foreach (vector candidate : candidates)
		{
			vector place = OnNavmesh(candidate);
			float hit = CoverDistance(place, right);
			if (hit < 0)
				continue;

			if (found && hit >= bestHit)
				continue;

			found = true;
			bestHit = hit;
			best = place;
		}

		return best;
	}

	// Snap a maneuvering step goal to nearby solid cover on the lee side of the
	// squad threat, so flanking pairs hug cover as they advance instead of
	// stopping in the open.
	protected vector SnapManeuverCover(IEntity body, vector goal, vector threat)
	{
		if (!body)
			return goal;

		vector origin = OnNavmesh(goal);
		vector toThreat = threat - origin;
		toThreat[1] = 0;
		if (toThreat.Length() <= 0.5)
			return goal;

		toThreat.Normalize();

		float stepDist = FlatDistance(body.GetOrigin(), origin);
		float maxRun = Math.Max(stepDist, StepLength()) + 3;
		float reach = Math.Clamp(CoverRadius(), 6, Math.Min(StepLength() * 0.5, 10));
		vector best = goal;
		float bestRun = -1;
		int bestKind = 0;
		bool found = false;

		for (int step = 0; step < 16; step++)
		{
			float angle = (Math.PI2 * step) / 16;
			vector dir = Vector(Math.Sin(angle), 0, Math.Cos(angle));

			float distance;
			int kind = ProbeCoverKind(origin, dir, reach, distance);
			if (kind < 2)
				continue;

			vector hit = origin + (dir * distance);
			hit[1] = origin[1];
			vector candidate;
			if (!LeeSpot(origin, hit, threat, candidate))
				continue;

			float fromSelf = FlatDistance(body.GetOrigin(), candidate);
			if (fromSelf < 2 || fromSelf > maxRun)
				continue;

			if (CoverCrowded(body, candidate) && kind <= bestKind)
				continue;

			float run = FlatDistance(origin, candidate);
			if (found && (kind < bestKind || (kind == bestKind && run >= bestRun)))
				continue;

			found = true;
			bestKind = kind;
			bestRun = run;
			best = candidate;
		}

		return best;
	}

	protected float CoverDistance(vector feet, vector right)
	{
		float left = RayCover(feet, right);
		float other = RayCover(feet, right * -1);
		float best = -1;

		if (left > 0.6 && left < 3.5)
			best = left;

		if (other > 0.6 && other < 3.5 && (best < 0 || other < best))
			best = other;

		return best;
	}

	protected float RayCover(vector feet, vector direction)
	{
		BaseWorld world;
		if (GetGame())
			world = GetGame().GetWorld();

		if (!world)
			return -1;

		direction[1] = 0;
		if (direction.Length() < 0.01)
			return -1;

		direction.Normalize();
		vector start = feet + Vector(0, 1.2, 0) + (direction * 0.35);
		vector end = start + (direction * 4);

		if (!m_CoverTrace)
			m_CoverTrace = new TraceParam();

		m_CoverTrace.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		m_CoverTrace.Start = start;
		m_CoverTrace.End = end;
		m_CoverTrace.Exclude = null;
		m_CoverTrace.TraceEnt = null;

		float fraction = world.TraceMove(m_CoverTrace, FilterCover);
		if (fraction >= 0.98)
			return -1;

		return fraction * 4;
	}

	protected bool FilterCover(
		IEntity entity,
		vector start = "0 0 0",
		vector dir = "0 0 0")
	{
		if (!entity)
			return true;

		if (ChimeraCharacter.Cast(entity))
			return false;

		return true;
	}

	protected vector OnNavmesh(vector position)
	{
		if (!m_Pathfinding)
			return position;

		vector corrected;
		if (!m_Pathfinding.GetClosestPositionOnNavmesh(
			position,
			Vector(2, 2, 2),
			corrected
		))
		{
			return position;
		}

		return corrected;
	}

	protected void IssuePair(
		notnull KK_AttackPair pair,
		EMovementType speed,
		float now)
	{
		vector axis;
		vector right;
		BuildAxis(axis, right);

		int slot = 0;
		// Above attack, avoid, retreat, and danger. CRX and Reaper reuse
		// those bands for a leftover target, and the plain move loses.
		float priority = KK_AgentMove.EnterBuildingPriorityLevel();
		if (IsTakeCover() && speed == EMovementType.SPRINT)
			priority = KK_AgentMove.SprintPriorityLevel();
		else if (IsTakeCover())
			priority = KK_AgentMove.AbsolutePriorityLevel();

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity())
				continue;

			float side = -1.5;
			if (slot == 1)
				side = 1.5;

			if (ContactManeuverOn() && !m_bAtPoint)
			{
				float widen = ContactFlank() / 6;
				if (widen < 1.5)
					widen = 1.5;
				if (widen > 6)
					widen = 6;

				if (side < 0)
					side = -widen;
				else
					side = widen;
			}

			slot++;
			// He is already on this slot, shooting, while a partner catches up.
			// A new sprint would drop the rifle again. A man on the point
			// is walking to cover, or he has been handed to the attack.
			if (m_mSettledAt.Contains(agent) || IsReleased(agent) || AtPointCover(agent))
				continue;

			if (ServingTreatment(agent))
				continue;

			if (HoldHealOrCover(agent, MoverFor(agent), now))
				continue;

			if (SteerByPassage(agent, speed, now))
				continue;

			if (PairEngaging(pair))
			{
				if (!HoldContactCover(agent, now))
					UseCoverHold(agent, now);
				continue;
			}

			if (PairResumeWait(pair))
			{
				UseCoverHold(agent, now);
				continue;
			}

			HoldContactCover(agent, now);
			DropPairCover(agent);

			// A new order, a stance change, or a look snap drops him off
			// the wall onto the side he climbed from.
			if (KK_AgentMove.CrossingObstacle(agent))
				continue;

			ReleaseCoverHold(agent);

			vector goal = pair.m_vGoal + (right * side);
			if (ContactManeuverOn() && !m_bAtPoint)
			{
				vector threat;
				if (SquadThreat(threat))
					goal = SnapManeuverCover(agent.GetControlledEntity(), goal, threat);
			}
			// Clear the enemy move before the sprint speed, or this step
			// runs along the facing instead of the lane.
			if (speed == EMovementType.SPRINT)
				KK_GarrisonHold.ReleaseCombatAim(agent);

			if (
				!KK_AgentMove.Issue(
					this,
					m_Group,
					agent,
					goal,
					m_mSoloHandlers,
					priority,
					speed
				) ||
				EngagePlantHolds(agent)
			)
				continue;

			SetCrouch(agent, false);
			ApplyWeaponForSpeed(agent, speed);
			if (speed == EMovementType.SPRINT)
			{
				ReleaseSprintLook(agent);
				KK_GarrisonHold.SetBoundSprintGoal(agent.GetControlledEntity(), goal);
				KK_GarrisonHold.FaceBoundSprint(agent.GetControlledEntity());
			}
		}

		pair.m_fLastOrderAt = now;
	}

	protected void SetPairSpeed(notnull KK_AttackPair pair, EMovementType speed, float now)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || m_mSettledAt.Contains(agent) || IsReleased(agent) || AtPointCover(agent))
				continue;

			if (ServingTreatment(agent))
				continue;

			if (HoldHealOrCover(agent, MoverFor(agent), now))
				continue;

			KK_AgentMove.SetWantedSpeed(agent, speed);
			if (EngagePlantHolds(agent))
				continue;

			ApplyWeaponForSpeed(agent, speed);
		}
	}

	// Dynamic combat speed for attack waypoints. Outside combat, keeps the
	// pace default. The return-to-cover move may sprint when the enemy is
	// far, and it stays weapon-up when that enemy is closer. Step movement
	// stays weapon-up, at a run or a walk.
	protected EMovementType DynamicAttackSpeed(
		notnull AIAgent agent,
		EMovementType baseSpeed,
		vector destination,
		float now,
		bool allowSprint = true)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return baseSpeed;

		float sprintRange = SprintRange();
		if (allowSprint && sprintRange <= 0)
		{
			m_mDynamicSpeed.Remove(agent);
			return baseSpeed;
		}

		vector threat;
		float threatDist;
		if (!NearestCombatThreat(body, threat, threatDist))
		{
			m_mDynamicSpeed.Remove(agent);
			if (!allowSprint && SquadContactOpen())
			{
				if (baseSpeed == EMovementType.SPRINT)
					return EMovementType.RUN;
				return baseSpeed;
			}
			return baseSpeed;
		}

		if (!allowSprint && sprintRange <= 0)
		{
			m_mDynamicSpeed.Remove(agent);
			if (baseSpeed == EMovementType.SPRINT)
				return EMovementType.RUN;
			return baseSpeed;
		}

		if (allowSprint)
		{
			float destDist = FlatDistance(body.GetOrigin(), destination);
			bool movingTowardNearThreat = false;
			if (threatDist <= COVER_PATH_THREAT_RANGE && destDist > 0.5 && threatDist > 0.5)
			{
				vector toDest = destination - body.GetOrigin();
				toDest[1] = 0;
				vector toThreat = threat - body.GetOrigin();
				toThreat[1] = 0;
				if (toDest.Length() > 0.5 && toThreat.Length() > 0.5)
				{
					toDest.Normalize();
					toThreat.Normalize();
					movingTowardNearThreat = vector.Dot(toDest, toThreat) > 0.35;
				}
			}

			if (
				!movingTowardNearThreat &&
				OpenCoverRadius() > 0 &&
				destDist > CoverStick() &&
				!HasNearbyCover(agent, body, threat, now)
			)
			{
				m_mDynamicSpeed.Set(agent, EMovementType.SPRINT);
				return EMovementType.SPRINT;
			}
		}

		float walkRange = WalkRange();
		bool hasPrev = m_mDynamicSpeed.Contains(agent);
		EMovementType prev = baseSpeed;
		if (hasPrev)
			prev = m_mDynamicSpeed.Get(agent);

		float sprintThreshold = sprintRange;
		if (hasPrev && prev == EMovementType.SPRINT)
			sprintThreshold = Math.Max(sprintRange - SPEED_HYSTERESIS, 0);

		float walkThreshold = walkRange;
		if (hasPrev && prev == EMovementType.WALK && walkRange > 0)
			walkThreshold = walkRange + SPEED_HYSTERESIS;

		EMovementType chosen = EMovementType.RUN;
		if (allowSprint && threatDist >= sprintThreshold)
			chosen = EMovementType.SPRINT;
		else if (walkRange > 0 && threatDist <= walkThreshold)
			chosen = EMovementType.WALK;

		m_mDynamicSpeed.Set(agent, chosen);
		return chosen;
	}

	// Nearest known enemy to this soldier: checks his own target, every
	// squadmate's live target, remembered squad threat, or incoming fire.
	protected bool NearestCombatThreat(
		notnull IEntity body,
		out vector threat,
		out float distance)
	{
		threat = vector.Zero;
		distance = 99999;
		vector origin = body.GetOrigin();
		bool found = false;

		vector own;
		if (ContactThreat(body, own))
		{
			threat = own;
			distance = FlatDistance(origin, own);
			found = true;
		}

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent mate : pair.m_aAgents)
			{
				if (!mate)
					continue;

				IEntity mateBody = mate.GetControlledEntity();
				if (!mateBody || mateBody == body)
					continue;

				vector seen;
				if (!ContactThreat(mateBody, seen))
					continue;

				float d = FlatDistance(origin, seen);
				if (!found || d < distance)
				{
					threat = seen;
					distance = d;
					found = true;
				}
			}
		}

		if (found)
			return true;

		vector remembered;
		if (SquadThreat(remembered))
		{
			threat = remembered;
			distance = FlatDistance(origin, remembered);
			return true;
		}

		vector shotDir;
		if (KK_GarrisonHold.ShotFrom(body, shotDir))
		{
			shotDir[1] = 0;
			if (shotDir.Length() > 0.01)
			{
				shotDir.Normalize();
				threat = origin + (shotDir * 50);
				distance = 50;
				return true;
			}
		}

		return false;
	}

	// Cached 4-direction solid-cover probe around the soldier.
	protected bool HasNearbyCover(
		notnull AIAgent agent,
		notnull IEntity body,
		vector threat,
		float now)
	{
		float radius = OpenCoverRadius();
		if (radius <= 0)
			return true;

		vector origin = body.GetOrigin();
		if (
			m_mNearbyCoverAt.Contains(agent) &&
			now - m_mNearbyCoverAt.Get(agent) < NEARBY_COVER_CACHE_MS &&
			m_mNearbyCoverPos.Contains(agent) &&
			FlatDistance(origin, m_mNearbyCoverPos.Get(agent)) < NEARBY_COVER_MOVE &&
			m_mNearbyCover.Contains(agent)
		)
			return m_mNearbyCover.Get(agent);

		vector toThreat = threat - origin;
		toThreat[1] = 0;
		if (toThreat.Length() > 0.5)
		{
			toThreat.Normalize();
		}
		else
		{
			toThreat = body.GetTransformAxis(2);
			toThreat[1] = 0;
			if (toThreat.Length() > 0.01)
				toThreat.Normalize();
			else
				toThreat = Vector(0, 0, 1);
		}

		vector right = Vector(-toThreat[2], 0, toThreat[0]);
		vector start = origin + Vector(0, 1.1, 0);

		bool hasCover =
			NearbyCoverRay(start, toThreat, radius) ||
			NearbyCoverRay(start, toThreat * -1, radius) ||
			NearbyCoverRay(start, right, radius) ||
			NearbyCoverRay(start, right * -1, radius);

		m_mNearbyCover.Set(agent, hasCover);
		m_mNearbyCoverAt.Set(agent, now);
		m_mNearbyCoverPos.Set(agent, origin);
		return hasCover;
	}

	protected bool NearbyCoverRay(vector start, vector direction, float reach)
	{
		IEntity hit;
		float dist = RayCoverSegment(start + (direction * 0.2), direction, reach, hit);
		if (dist < 0.15)
			return false;

		string material = m_CoverTrace.TraceMaterial;
		if (CoverNameIsFoliage(hit, material) || CoverNameIsRoad(hit, material))
			return false;

		return true;
	}

	// A sprint bound drops the rifle so the run is not cut short. Walk, jog,
	// and a hold keep it up.
	protected void ApplyWeaponForSpeed(AIAgent agent, EMovementType speed)
	{
		if (!agent)
			return;

		// The dash and the rifle raise belong to the push. A bandage
		// has the hands and the feet on advance, bound, and take cover.
		if (KK_GarrisonHold.HealHolding(agent))
		{
			KK_GarrisonHold.SetBoundSprint(agent, false);
			KK_GarrisonHold.HoldForHeal(agent);
			return;
		}

		if (speed == EMovementType.SPRINT)
		{
			KK_GarrisonHold.SetBoundSprint(agent, true);
			KK_GarrisonHold.SetAdvancing(agent, false);
			if (!KK_GarrisonHold.EngageOwnsTurn(agent))
				SetWeapon(agent, false);
			return;
		}

		KK_GarrisonHold.NoteOrderedSpeed(agent, speed);
		bool wasSprinting = KK_GarrisonHold.IsBoundSprint(agent);
		KK_GarrisonHold.SetBoundSprint(agent, false);
		KK_GarrisonHold.SetCoverScramble(agent, false);
		KK_GarrisonHold.SetAdvancing(agent, true);
		if (wasSprinting)
			KK_GarrisonHold.RaiseAfterSprint(agent);
		else if (!KK_GarrisonHold.EngageHoldWeapon(agent))
			SetWeapon(agent, true);
	}

	protected bool UpdateDoors(notnull KK_AttackPair pair)
	{
		bool waiting = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity() || IsReleased(agent) || AtPointCover(agent))
				continue;

			IEntity door;
			if (m_mDoors.Contains(agent))
				door = m_mDoors.Get(agent);

			if (PassageHandlesDoors())
			{
				if (PassageDoorWait(agent))
					waiting = true;
				continue;
			}

			if (KK_DoorAssist.Handle(agent, pair.m_vGoal, door))
			{
				waiting = true;
				KK_AgentMove.SetWantedSpeed(agent, EMovementType.WALK);
				ApplyWeaponForSpeed(agent, EMovementType.WALK);
			}

			m_mDoors.Set(agent, door);
		}

		return waiting;
	}

	protected void StopPair(notnull KK_AttackPair pair)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || IsReleased(agent) || AtPointCover(agent))
				continue;

			CancelAgent(agent);
			KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
		}

		// Crouch before the raise. A stance change after the raise puts the
		// rifle back down, and the next ask then thinks it is already up.
		SetPairCrouch(pair, true);

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || IsReleased(agent) || AtPointCover(agent))
				continue;

			ApplyWeaponForSpeed(agent, EMovementType.IDLE);
		}
	}

	protected void SetPairCrouch(notnull KK_AttackPair pair, bool crouch)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (IsReleased(agent) || AtPointCover(agent) || ServingTreatment(agent))
				continue;

			if (KK_GarrisonHold.HealHolding(agent))
				continue;

			SetCrouch(agent, crouch);
		}
	}

	protected void SetCrouch(AIAgent agent, bool crouch)
	{
		if (!agent)
			return;

		// A stance change cancels a climb. He drops back on the near side.
		if (KK_AgentMove.CrossingObstacle(agent))
			return;

		if (KK_GarrisonHold.HealHolding(agent))
			return;

		bool wasCrouched = m_Crouched.Contains(agent);
		if (wasCrouched == crouch)
			return;

		IEntity body = agent.GetControlledEntity();
		if (!body)
			return;

		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				body.FindComponent(CharacterControllerComponent)
			);

		if (!controller)
			return;

		if (crouch)
		{
			controller.SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOCROUCH);
			m_Crouched.Insert(agent);
			return;
		}

		controller.SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOERECTED);
		m_Crouched.RemoveItem(agent);
	}

	// Crouch, prone, or stand. SetCrouch only tracks crouch against stand,
	// so a man already prone would never be told to rise.
	protected void SetContactStance(AIAgent agent, ECharacterStance stance)
	{
		if (!agent || KK_AgentMove.CrossingObstacle(agent))
			return;

		IEntity body = agent.GetControlledEntity();
		if (!body)
			return;

		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				body.FindComponent(CharacterControllerComponent)
			);
		if (!controller)
			return;

		if (stance == ECharacterStance.CROUCH)
			m_Crouched.Insert(agent);
		else
			m_Crouched.RemoveItem(agent);

		if (controller.GetStance() == stance)
		{
			m_mStanceAsk.Remove(agent);
			m_mStanceAskAt.Remove(agent);
			return;
		}

		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();

		// The reported stance stays on the old pose until the change
		// finishes. Asking again in that window starts the motion over.
		if (
			m_mStanceAsk.Contains(agent) &&
			m_mStanceAsk.Get(agent) == stance &&
			m_mStanceAskAt.Contains(agent) &&
			now - m_mStanceAskAt.Get(agent) < STANCE_ASK_RETRY_MS
		)
			return;

		if (stance == ECharacterStance.PRONE)
			controller.SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOPRONE);
		else if (stance == ECharacterStance.CROUCH)
			controller.SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOCROUCH);
		else
			controller.SetStanceChange(ECharacterStanceChange.STANCECHANGE_TOERECTED);

		m_mStanceAsk.Set(agent, stance);
		m_mStanceAskAt.Set(agent, now);
	}

	// Where a corner lean should look. A known threat, otherwise down the lane.
	protected vector CoverInterest(IEntity body)
	{
		vector threat;
		if (ContactThreat(body, threat))
			return threat;

		return body.GetOrigin() + (AdvanceAxis() * 30);
	}

	// Prone eye is blocked and a standing eye is not. He rises for that shot.
	protected bool MustStandForShot(IEntity body)
	{
		vector threat;
		if (!body || !ContactThreat(body, threat))
			return false;

		vector low = body.GetOrigin() + Vector(0, 0.45, 0);
		vector high = body.GetOrigin() + Vector(0, 1.6, 0);
		return !StanceSees(body, low, threat) && StanceSees(body, high, threat);
	}

	// The game marks the weapon obstructed when the barrel is in the cover.
	// Standing clears that state, so the decision stays for this spot.
	// Otherwise he would crouch again on the next pass.
	protected bool CrouchBarrelBlocked(AIAgent agent, IEntity body)
	{
		if (!agent || !body)
			return false;

		if (m_BarrelStand.Contains(agent))
			return true;

		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				body.FindComponent(CharacterControllerComponent)
			);
		if (!controller || controller.GetStance() == ECharacterStance.STAND)
			return false;

		if (!controller.IsWeaponRaised())
			return false;

		if (!WeaponObstructionAtLeast(body, EWeaponObstructedState.SLIGHTLY_OBSTRUCTED))
			return false;

		m_BarrelStand.Insert(agent);
		return true;
	}

	// True when the raised weapon is at least this obstructed. Clear and
	// invalid tests do not count.
	protected bool WeaponObstructionAtLeast(IEntity body, EWeaponObstructedState minState)
	{
		if (!body)
			return false;

		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				body.FindComponent(CharacterControllerComponent)
			);
		if (!controller)
			return false;

		EWeaponObstructedState state = controller.GetWeaponObstructedState();
		if (state == EWeaponObstructedState.INVALID || state == EWeaponObstructedState.UNOBSTRUCTED)
			return false;

		return state >= minState;
	}

	// Raised weapon is fully in nearby cover/wall geometry, so he cannot shoot.
	// Slight and significant obstruction can still fire, and those stay on the spot.
	protected bool WeaponBarrelObstructed(IEntity body)
	{
		if (!body)
			return false;

		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				body.FindComponent(CharacterControllerComponent)
			);
		if (!controller)
			return false;

		if (!controller.IsWeaponRaised() || controller.IsReloading() || controller.IsChangingItem())
			return false;

		return controller.GetWeaponObstructedState() == EWeaponObstructedState.FULLY_OBSTRUCTED_CANT_FIRE;
	}

	// True when standing with a raised weapon is still physically obstructed
	// by nearby cover/wall geometry so the soldier cannot shoot.
	protected bool StandingBarrelObstructed(IEntity body)
	{
		if (!WeaponBarrelObstructed(body))
			return false;

		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				body.FindComponent(CharacterControllerComponent)
			);
		return controller && controller.GetStance() == ECharacterStance.STAND;
	}

	protected void ClearBarrelBackoffState(AIAgent agent, bool resetTries = true)
	{
		if (!agent)
			return;

		m_BarrelBackoff.RemoveItem(agent);
		m_mBarrelObstructAt.Remove(agent);
		if (resetTries)
		{
			m_mBarrelBackoffs.Remove(agent);
			m_mBarrelBackoffCool.Remove(agent);
		}

		IEntity body = agent.GetControlledEntity();
		if (body)
			KK_GarrisonHold.SetBarrelBackoff(body, false);
	}

	// Finds a short step away from the obstructing wall/fence so the raised
	// weapon barrel clears the obstacle and the soldier can shoot.
	protected bool PickBarrelBackoffSpot(
		IEntity body,
		vector wall,
		out vector backSpot)
	{
		if (!body || !m_Pathfinding)
			return false;

		vector origin = body.GetOrigin();
		backSpot = origin;

		vector blockDir = vector.Zero;
		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				body.FindComponent(CharacterControllerComponent)
			);
		if (controller)
		{
			AimingComponent aiming = controller.GetAimingComponent();
			if (aiming)
			{
				blockDir = aiming.GetAimingDirectionWorld();
				blockDir[1] = 0;
			}
		}

		if (blockDir.Length() <= 0.1)
		{
			vector transform[4];
			body.GetWorldTransform(transform);
			blockDir = transform[2];
			blockDir[1] = 0;
		}

		if (blockDir.Length() <= 0.1)
		{
			blockDir = wall;
			blockDir[1] = 0;
		}

		if (blockDir.Length() <= 0.1)
		{
			blockDir = CoverInterest(body) - origin;
			blockDir[1] = 0;
		}

		if (blockDir.Length() <= 0.1)
			return false;

		blockDir.Normalize();
		vector away = -blockDir;
		vector right = Vector(-away[2], 0, away[0]);

		vector threat;
		bool hasThreat = ContactThreat(body, threat);
		float clearReach = 1.4;
		float currentClear = BarrelClearance(body, origin, blockDir, clearReach);

		float maxStep = CoverStick() - 0.15;
		if (maxStep < 0.95)
			maxStep = 0.95;

		float rawSteps[3] = { 1.45, 1.95, 1.05 };
		float angles[7] = { 0, -35, 35, -70, 70, -95, 95 };

		bool foundBest = false;
		float bestClear = currentClear + 0.15;
		vector bestSpot = origin;

		for (int s = 0; s < 3; s++)
		{
			float dist = rawSteps[s];
			if (dist > maxStep)
				dist = maxStep;

			for (int a = 0; a < 7; a++)
			{
				float rad = angles[a] * Math.DEG2RAD;
				vector dir = (away * Math.Cos(rad)) + (right * Math.Sin(rad));
				vector raw = origin + (dir * dist);
				raw[1] = origin[1];

				vector candidate;
				if (!m_Pathfinding.GetClosestPositionOnNavmesh(raw, Vector(0.75, 1.5, 0.75), candidate))
					continue;

				if (Math.AbsFloat(candidate[1] - origin[1]) > 1.2)
					continue;

				float moved = FlatDistance(origin, candidate);
				if (moved < 0.75 || moved > maxStep + 0.35)
					continue;

				vector moveDir = candidate - origin;
				moveDir[1] = 0;
				moveDir.Normalize();
				if (vector.Dot(moveDir, blockDir) > 0.25)
					continue;

				if (!BackoffPathClear(body, origin, candidate))
					continue;

				vector aimToward = blockDir;
				if (hasThreat)
				{
					vector toThreat = threat - candidate;
					toThreat[1] = 0;
					if (toThreat.Length() > 0.5)
					{
						toThreat.Normalize();
						aimToward = toThreat;
					}
				}

				float clearance = BarrelClearance(body, candidate, aimToward, clearReach);
				if (clearance >= clearReach - 0.05)
				{
					backSpot = candidate;
					return true;
				}

				if (clearance > bestClear)
				{
					bestClear = clearance;
					bestSpot = candidate;
					foundBest = true;
				}
			}
		}

		if (foundBest)
		{
			backSpot = bestSpot;
			return true;
		}

		// The obstruction can be a thin post the clearance ray misses.
		// A short step straight back is still the move that unsticks him.
		float fallback = 1.15;
		if (fallback > maxStep)
			fallback = maxStep;
		vector rawBack = origin + (away * fallback);
		rawBack[1] = origin[1];
		vector fallbackSpot;
		if (
			m_Pathfinding.GetClosestPositionOnNavmesh(rawBack, Vector(0.75, 1.5, 0.75), fallbackSpot) &&
			Math.AbsFloat(fallbackSpot[1] - origin[1]) <= 1.2
		)
		{
			float moved = FlatDistance(origin, fallbackSpot);
			if (moved >= 0.75 && moved <= maxStep + 0.35 && BackoffPathClear(body, origin, fallbackSpot))
			{
				backSpot = fallbackSpot;
				return true;
			}
		}

		return false;
	}

	protected bool BackoffPathClear(IEntity body, vector from, vector to)
	{
		BaseWorld world;
		if (GetGame())
			world = GetGame().GetWorld();
		if (!world)
			return true;

		vector delta = to - from;
		delta[1] = 0;
		float dist = delta.Length();
		if (dist <= 0.35)
			return true;

		delta = delta / dist;
		float reach = dist - 0.3;
		if (reach <= 0.1)
			return true;

		if (!m_CoverTrace)
			m_CoverTrace = new TraceParam();

		float heights[2] = { 0.65, 1.25 };
		for (int i = 0; i < 2; i++)
		{
			vector start = from + Vector(0, heights[i], 0) + (delta * 0.2);
			m_CoverTrace.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
			m_CoverTrace.Start = start;
			m_CoverTrace.End = start + (delta * reach);
			m_CoverTrace.Exclude = body;
			m_CoverTrace.TraceEnt = null;

			float fraction = world.TraceMove(m_CoverTrace, FilterCover);
			if (fraction >= 0.98)
				continue;

			IEntity hit = m_CoverTrace.TraceEnt;
			string material = m_CoverTrace.TraceMaterial;
			if (!CoverNameIsFoliage(hit, material) && !CoverNameIsRoad(hit, material))
				return false;
		}

		return true;
	}

	protected float BarrelClearance(IEntity body, vector spot, vector aimDir, float reach)
	{
		BaseWorld world;
		if (GetGame())
			world = GetGame().GetWorld();
		if (!world || reach <= 0)
			return reach;

		if (!m_CoverTrace)
			m_CoverTrace = new TraceParam();

		vector start = spot + Vector(0, 1.4, 0);
		m_CoverTrace.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		m_CoverTrace.Start = start;
		m_CoverTrace.End = start + (aimDir * reach);
		m_CoverTrace.Exclude = body;
		m_CoverTrace.TraceEnt = null;

		float fraction = world.TraceMove(m_CoverTrace, FilterCover);
		if (fraction >= 0.98)
			return reach;

		IEntity hit = m_CoverTrace.TraceEnt;
		string material = m_CoverTrace.TraceMaterial;
		if (CoverNameIsFoliage(hit, material) || CoverNameIsRoad(hit, material))
			return reach;

		return fraction * reach;
	}

	// Planted and still unable to shoot because the barrel is in the wall.
	// Stand first if he is low, then take a short step back.
	protected bool TryBarrelBackoffFromPlant(
		AIAgent agent,
		IEntity body,
		float now,
		vector wall,
		vector spot,
		bool have)
	{
		if (!agent || !body)
			return false;

		if (!WeaponBarrelObstructed(body))
		{
			m_mBarrelObstructAt.Remove(agent);
			return false;
		}

		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				body.FindComponent(CharacterControllerComponent)
			);
		if (controller && controller.GetStance() != ECharacterStance.STAND)
		{
			SetContactStance(agent, ECharacterStance.STAND);
			return false;
		}

		if (
			m_mBarrelBackoffCool.Contains(agent) &&
			now - m_mBarrelBackoffCool.Get(agent) < COVER_BARREL_BACKOFF_COOL_MS
		)
			return false;

		if (!m_mBarrelObstructAt.Contains(agent))
		{
			m_mBarrelObstructAt.Set(agent, now);
			return false;
		}

		if (now - m_mBarrelObstructAt.Get(agent) < COVER_BARREL_BACKOFF_MS)
			return false;

		int tries = 0;
		if (m_mBarrelBackoffs.Contains(agent))
			tries = m_mBarrelBackoffs.Get(agent);

		if (tries >= COVER_BARREL_MAX_BACKOFFS)
			return AbandonObstructedCover(agent, body, now, spot, have);

		vector backSpot;
		if (!PickBarrelBackoffSpot(body, wall, backSpot))
		{
			m_mBarrelBackoffCool.Set(agent, now);
			if (tries > 0)
				return AbandonObstructedCover(agent, body, now, spot, have);
			return false;
		}

		tries = tries + 1;
		m_mBarrelBackoffs.Set(agent, tries);
		m_mContactCover.Set(agent, backSpot);
		if (have)
			m_mContactWall.Set(agent, wall);
		m_mContactOrder.Set(agent, now);
		m_BarrelBackoff.Insert(agent);
		m_mBarrelObstructAt.Remove(agent);
		KK_GarrisonHold.SetBarrelBackoff(body, true);

		CancelAgent(agent);
		StopAdvanceAgent(agent);
		KK_GarrisonHold.SetCoverScramble(body, false);
		KK_GarrisonHold.SetCoverApproach(body, false);
		KK_GarrisonHold.SetCoverSnap(body, false);
		KK_GarrisonHold.SetPinned(body, false);
		KK_GarrisonHold.ReleaseEngageFeet(agent);
		KK_GarrisonHold.LockSprintMove(body, false);
		SetContactStance(agent, ECharacterStance.STAND);
		ApplyWeaponForSpeed(agent, EMovementType.WALK);
		if (!KK_GarrisonHold.EngageHoldWeapon(body))
			SetWeapon(agent, true);
		KK_AgentMove.SetWantedSpeed(agent, EMovementType.WALK);
		KK_GarrisonHold.SnapToCover(
			body,
			backSpot,
			CoverInterest(body),
			FlatDistance(body.GetOrigin(), backSpot),
			ECharacterStance.STAND
		);
		KK_GarrisonHold.PressPerceivedEnemy(agent);

		if (SCR_BaseGameMode.KK_LogEnabled())
		{
			PrintFormat(
				"KK: Attack %1 barrel blocked, backing off to %2",
				SoldierName(agent),
				backSpot
			);
		}

		return true;
	}

	protected bool ContinueBarrelBackoff(
		AIAgent agent,
		IEntity body,
		float now,
		vector spot,
		bool have)
	{
		if (!agent || !body || !m_BarrelBackoff.Contains(agent))
			return false;

		float gap = 999;
		if (have)
			gap = FlatDistance(body.GetOrigin(), spot);

		bool ordered = m_mContactOrder.Contains(agent) && m_mContactOrder.Get(agent) >= 0;
		bool settled =
			ordered &&
			now - m_mContactOrder.Get(agent) >= COVER_BACKOFF_SETTLE_MS &&
			FlatSpeed(agent) <= COVER_SNAP_STOP;
		bool arrived = (have && gap <= COVER_SNAP_REACH) || settled;
		if (arrived)
		{
			ClearBarrelBackoffState(agent, false);
			return false;
		}

		KK_GarrisonHold.SetCoverScramble(body, false);
		KK_GarrisonHold.SetCoverApproach(body, true);
		KK_GarrisonHold.SetPinned(body, false);
		KK_GarrisonHold.ReleaseEngageFeet(agent);
		KK_GarrisonHold.LockSprintMove(body, false);
		KK_GarrisonHold.LeanToward(body, vector.Zero);
		SetContactStance(agent, ECharacterStance.STAND);
		ApplyWeaponForSpeed(agent, EMovementType.WALK);
		if (!KK_GarrisonHold.EngageHoldWeapon(body))
			SetWeapon(agent, true);
		KK_AgentMove.SetWantedSpeed(agent, EMovementType.WALK);
		if (have)
		{
			KK_GarrisonHold.SnapToCover(
				body,
				spot,
				CoverInterest(body),
				gap,
				ECharacterStance.STAND
			);
		}
		KK_GarrisonHold.PressPerceivedEnemy(agent);
		return true;
	}

	// Backing off did not clear the barrel. Leave this spot and take another.
	protected bool AbandonObstructedCover(
		AIAgent agent,
		IEntity body,
		float now,
		vector spot,
		bool have)
	{
		ClearBarrelBackoffState(agent, true);
		m_BarrelStand.RemoveItem(agent);
		if (have)
		{
			RememberLeftCover(agent);
			ReleaseCoverPost(agent);
			m_mContactCover.Remove(agent);
			m_mContactWall.Remove(agent);
			m_mContactKind.Remove(agent);
			m_mContactOrder.Remove(agent);
			m_bSkipCover = true;
			m_vSkipCover = spot;
		}

		vector newSpot;
		vector newWall;
		int newKind;
		bool picked = PickContactCover(
			body,
			newSpot,
			newWall,
			newKind,
			0,
			0,
			SeekCoverTowardPoint(),
			0,
			true
		);
		m_bSkipCover = false;
		if (!picked)
		{
			m_mBarrelBackoffCool.Set(agent, now);
			m_mCoverMissAt.Set(agent, now);
			return false;
		}

		m_mContactCover.Set(agent, newSpot);
		m_mContactWall.Set(agent, newWall);
		m_mContactKind.Set(agent, newKind);
		BindCoverPost(agent);
		m_mContactOrder.Remove(agent);
		KK_GarrisonHold.SetPinned(body, false);
		KK_GarrisonHold.ReleaseEngageFeet(agent);

		if (SCR_BaseGameMode.KK_LogEnabled())
		{
			PrintFormat(
				"KK: Attack %1 barrel still blocked, leaving cover for %2",
				SoldierName(agent),
				newSpot
			);
		}

		return true;
	}

	protected bool StanceSees(IEntity body, vector from, vector threat)
	{
		BaseWorld world;
		if (GetGame())
			world = GetGame().GetWorld();
		if (!world)
			return true;

		vector flat = threat - from;
		flat[1] = 0;
		if (flat.Length() < 0.5)
			return true;

		if (!m_CoverTrace)
			m_CoverTrace = new TraceParam();

		m_CoverTrace.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		m_CoverTrace.Start = from;
		m_CoverTrace.End = threat + Vector(0, 1.2, 0);
		m_CoverTrace.Exclude = body;
		m_CoverTrace.TraceEnt = null;

		float fraction = world.TraceMove(m_CoverTrace, FilterCover);
		return fraction >= 0.98;
	}

	protected void Scan(notnull KK_AttackPair pair, float now)
	{
		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
			return;

		vector direction = axis;
		if (now - pair.m_fPauseSince >= 1000)
		{
			direction = (axis * 0.75) + (right * (0.65 * pair.m_iSide));
			if (direction.Length() > 0.01)
				direction.Normalize();
		}

		LookAlong(pair, direction, SCAN_ASIDE);
	}

	protected void LookDownLane(notnull KK_AttackPair pair)
	{
		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
			return;

		LookAlong(pair, axis, SCAN_AHEAD);
	}

	protected void LookAlong(
		notnull KK_AttackPair pair,
		vector direction,
		float distance)
	{
		if (direction.Length() < 0.01)
			return;

		direction.Normalize();

		foreach (AIAgent agent : pair.m_aAgents)
			LookAgentAlong(agent, direction, distance);
	}

	protected void LookAgentAlong(
		notnull AIAgent agent,
		vector direction,
		float distance)
	{
		if (!agent.GetControlledEntity() || IsReleased(agent))
			return;

		if (direction.Length() < 0.01)
			return;

		direction.Normalize();

		KK_GarrisonHold.SnapAimPose(agent.GetControlledEntity(), vector.Zero);
		vector eye = agent.GetControlledEntity().GetOrigin();
		eye = eye + Vector(0, 1.6, 0);
		LookAt(agent, eye + (direction * distance), LANE_LOOK);
	}

	protected void LookAtContact(notnull KK_AttackPair pair)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || IsReleased(agent))
				continue;

			KK_GarrisonHold.SnapAimPose(agent.GetControlledEntity(), vector.Zero);
		}
	}

	// Drop a leftover hold look before the bound sprint puts its own look
	// on the path.
	protected void ReleaseSprintLook(notnull AIAgent agent)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return;

		if (KK_GarrisonHold.EngageOwnsTurn(body))
			return;

		KK_GarrisonHold.ClearSprintLook(body);
		CancelLook(agent);
	}

	protected void LookAt(notnull AIAgent agent, vector point, float priority = 4)
	{
		if (KK_GarrisonHold.PerceivedFireActive(agent) || KK_GarrisonHold.EngageOwnsTurn(agent))
			return;

		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(agent);
		if (!soldier || !soldier.m_UtilityComponent)
			return;

		if (!soldier.m_UtilityComponent.m_LookAction)
			return;

		soldier.m_UtilityComponent.m_LookAction.KK_Track(point, priority, 1.5);
	}

	protected void CancelLook(AIAgent agent)
	{
		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(agent);
		if (!soldier || !soldier.m_UtilityComponent)
			return;

		if (soldier.m_UtilityComponent.m_LookAction)
			soldier.m_UtilityComponent.m_LookAction.Cancel();

		KK_GarrisonHold.SnapAimPose(agent.GetControlledEntity(), vector.Zero);
	}

	protected bool Reached(notnull KK_AttackPair pair)
	{
		float worst = 0;
		bool any = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity())
				continue;

			// Still on the obstacle. The flat distance already says he
			// is at the slot, and stopping here ends the climb.
			if (KK_AgentMove.CrossingObstacle(agent))
				return false;

			float distance = FlatDistance(
				agent.GetControlledEntity().GetOrigin(),
				pair.m_vGoal
			);

			if (!any || distance > worst)
				worst = distance;

			any = true;
		}

		if (!any)
			return false;

		return worst <= STEP_REACH;
	}

	protected bool PairAtTarget(notnull KK_AttackPair pair)
	{
		bool any = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity())
				continue;

			any = true;
			if (!ReachedDestination(agent.GetControlledEntity().GetOrigin()))
				return false;
		}

		return any;
	}

	protected bool AllNearTarget()
	{
		if (!HasSoldiers())
			return false;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair || !PairAlive(pair))
				continue;

			if (!PairAtTarget(pair))
				return false;
		}

		return true;
	}

	protected bool IsLeapfrog()
	{
		if (!PushByBounds())
			return false;

		return LivePairCount() >= 2;
	}

	protected bool IsTakeCover()
	{
		if (!m_AttackWaypoint)
			return false;

		return m_AttackWaypoint.GetPace() == KK_EAttackPace.TAKE_COVER;
	}

	// Bound and take cover both leapfrog. A take cover order with one pair
	// sprints alone instead.
	protected bool PushByBounds()
	{
		if (!m_AttackWaypoint)
			return false;

		KK_EAttackPace pace = m_AttackWaypoint.GetPace();
		return pace == KK_EAttackPace.BOUND ||
			pace == KK_EAttackPace.TAKE_COVER;
	}

	// One soldier of the sprinting pair reaches his own step and the move
	// ends for him. Until his partner arrives the sprint would leave him
	// standing with the rifle down. He holds that step, so he can shoot
	// from there. His partner keeps his own sprint.
	protected void SettleArrivedMembers(notnull KK_AttackPair pair, float now)
	{
		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
			return;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity() || IsReleased(agent) || AtPointCover(agent))
				continue;

			if (ServingTreatment(agent))
				continue;

			if (HoldHealOrCover(agent, MoverFor(agent), now))
				continue;

			// Engage planted him. That stop is not an arrival on the slot.
			if (EngagePlantHolds(agent))
			{
				HoldEngageMove(agent, MoverFor(agent), now);
				continue;
			}

			// The sprint order from this frame has not started yet. A speed of
			// zero here is him standing at the start, not him waiting at the slot.
			KK_AttackMover mover = MoverFor(agent);
			if (now - mover.m_fLastOrderAt < 400)
				continue;

			// On the wall, and already inside the slot radius. Cancelling
			// here drops him back on the side he climbed from.
			if (KK_AgentMove.CrossingObstacle(agent))
				continue;

			vector origin = agent.GetControlledEntity().GetOrigin();
			vector goal = AgentStepGoal(agent, pair);
			vector slot = goal + (right * MemberSide(pair, agent));
			float reach = STEP_REACH;
			if (mover.m_bFinal)
				reach = COVER_REACH;

			bool nearSlot = FlatDistance(origin, slot) <= reach;
			// A final step is his own side of the lane. The pair center is
			// inside the old reach, and stopping there put both men together.
			bool nearGoal = !mover.m_bFinal && FlatDistance(origin, goal) <= STEP_REACH;
			bool stopped = FlatSpeed(agent) <= MEMBER_STOP;

			if ((!nearSlot && !nearGoal) || !stopped)
			{
				if (!m_mSettledAt.Contains(agent))
					continue;

				m_mSettledAt.Remove(agent);
				KK_GarrisonHold.SetReturnFire(agent, false);
				KK_GarrisonHold.SetPinned(agent.GetControlledEntity(), false);
				SetCrouch(agent, false);
				// The hold cancelled his move. The next maintain gives
				// the sprint back on this pass.
				mover.m_fLastOrderAt = 0;
				continue;
			}

			bool started = !m_mSettledAt.Contains(agent);
			if (started)
			{
				CancelAgent(agent);
				KK_GarrisonHold.BrakeToZero(agent.GetControlledEntity());
				// Sprint keeps the rifle down in the engine. Walk now, and
				// send the stay on a later pass so this cancel cannot drop it.
				// Crouch before the raise, or the stance change puts it down
				// and the next ask thinks it is already up.
				KK_AgentMove.SetWantedSpeed(agent, EMovementType.WALK);
				SetCrouch(agent, true);
				ApplyWeaponForSpeed(agent, EMovementType.WALK);
				m_mSettledAt.Set(agent, now);
				pair.m_fRifleAt = now;
			}
			else if (now - m_mSettledAt.Get(agent) >= KK_AgentMove.REISSUE_INTERVAL_MS)
			{
				IssueSettledStay(agent, now);
			}
			else if (
				now - pair.m_fRifleAt >= OVERWATCH_RAISE_MS &&
				!KK_GarrisonHold.WeaponIsRaised(agent.GetControlledEntity())
			)
			{
				KK_GarrisonHold.RaiseAfterSprint(agent);
				pair.m_fRifleAt = now;
			}

			KK_GarrisonHold.SetPinned(agent.GetControlledEntity(), true);
			LookAgentDownLane(agent, axis);
		}
	}

	protected bool PairStopped(notnull KK_AttackPair pair)
	{
		bool any = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity())
				continue;

			any = true;
			if (FlatSpeed(agent) > MEMBER_STOP)
				return false;
		}

		return any;
	}

	// Men who are down do not hold the next bound. A fighter has arrived
	// when he is on the step. One fighter who has stopped is enough cover
	// once the handoff time has run, so a partner still on the way does
	// not stall the pair that is waiting.
	protected bool CoverReady(notnull KK_AttackPair pair, float now)
	{
		if (pair.m_bRegroup)
			return false;

		int fighters = 0;
		int arrived = 0;
		bool stopped = false;
		bool engageHold = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!CanFight(agent))
				continue;

			fighters++;
			// On the wall he is close to the slot and almost stopped.
			// That is not the cover handoff.
			if (KK_AgentMove.CrossingObstacle(agent))
				continue;

			// Stopped by the shot or self-heal, including inside the slot radius.
			// That is not an arrival and it does not start the handoff.
			if (EngagePlantHolds(agent) || KK_GarrisonHold.HealHolding(agent))
			{
				engageHold = true;
				continue;
			}

			if (CloseToOwnSlot(agent, pair))
				arrived++;

			if (FlatSpeed(agent) <= MEMBER_STOP)
				stopped = true;
		}

		// Nobody left who can cover. The pair that is waiting has to go.
		if (fighters == 0)
			return true;

		if (arrived == fighters)
			return true;

		// This pair is engaging, so the bound does not finish under them.
		// Another pair's fight does not hold this handoff.
		if (!IsTakeCover())
		{
			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (SoldierContact(agent))
					return false;
			}
		}

		// An engage plant is not a bound arrival. Hold the handoff clock
		// until that plant ends, then keep waiting out the rest.
		if (engageHold)
		{
			HoldEngagePairClocks(pair, now);
			return false;
		}

		if (!stopped || CoverHandoffMs() <= 0)
			return false;

		if (pair.m_fFirstStopAt <= 0)
			pair.m_fFirstStopAt = now;

		return now - pair.m_fFirstStopAt >= CoverHandoffMs();
	}

	protected bool FightersArrived(notnull KK_AttackPair pair)
	{
		bool any = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!CanFight(agent))
				continue;

			any = true;
			if (EngagePlantHolds(agent))
				return false;

			if (KK_AgentMove.CrossingObstacle(agent))
				return false;

			if (!CloseToOwnSlot(agent, pair))
				return false;
		}

		return any;
	}

	// His own step. The pair goal is only a fallback for a man who has
	// not been given one yet.
	protected vector AgentStepGoal(AIAgent agent, notnull KK_AttackPair pair)
	{
		if (agent && m_mMovers.Contains(agent))
		{
			KK_AttackMover mover = m_mMovers.Get(agent);
			if (mover && mover.m_bHasGoal)
				return mover.m_vGoal;
		}

		return pair.m_vGoal;
	}

	// The point he was ordered to, including his side of the pair. On the
	// last step that side is the only place that counts, or both men stop
	// on the center.
	protected bool CloseToOwnSlot(AIAgent agent, notnull KK_AttackPair pair)
	{
		if (!agent || !agent.GetControlledEntity())
			return false;

		vector goal = AgentStepGoal(agent, pair);
		vector slot = goal;
		float reach = STEP_REACH;

		if (m_mMovers.Contains(agent))
		{
			KK_AttackMover mover = m_mMovers.Get(agent);
			if (mover && mover.m_bHasGoal)
			{
				vector axis;
				vector right;
				BuildAxis(axis, right);
				slot = mover.m_vGoal + (right * MemberSide(pair, agent));
				if (mover.m_bFinal)
					reach = COVER_REACH;
			}
		}

		return FlatDistance(agent.GetControlledEntity().GetOrigin(), slot) <= reach;
	}

	protected KK_AttackPair PairOf(AIAgent agent)
	{
		if (!agent || !m_mPairOf.Contains(agent))
			return null;

		return PairAt(m_mPairOf.Get(agent));
	}

	// Every fighter's own step is the last one, on his lane at the point.
	protected bool MembersFinished(notnull KK_AttackPair pair)
	{
		bool any = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!CanFight(agent))
				continue;

			any = true;
			KK_AttackMover mover = MoverFor(agent);
			if (!mover.m_bHasGoal || !mover.m_bFinal)
				return false;
		}

		return any;
	}

	protected bool CanFight(AIAgent agent)
	{
		if (!agent)
			return false;

		IEntity body = agent.GetControlledEntity();
		if (!body)
			return false;

		CharacterControllerComponent controller = CharacterControllerComponent.Cast(
			body.FindComponent(CharacterControllerComponent)
		);
		if (!controller)
			return true;

		if (controller.IsDead() || controller.IsUnconscious())
			return false;

		return true;
	}

	protected float CoverHandoffMs()
	{
		if (!m_AttackWaypoint)
			return 2000;

		return m_AttackWaypoint.GetCoverHandoff() * 1000;
	}

	protected float FlatSpeed(notnull AIAgent agent)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return 0;

		Physics physics = body.GetPhysics();
		if (!physics)
			return 0;

		vector velocity = physics.GetVelocity();
		velocity[1] = 0;
		return velocity.Length();
	}

	// Speed while going to cover. Stuck detection uses this. The threat check uses the nav path.
	protected vector CoverTravelDir(IEntity body, vector coverSpot, out float speed)
	{
		speed = 0;
		if (!body)
			return vector.Zero;

		Physics physics = body.GetPhysics();
		if (physics)
		{
			vector velocity = physics.GetVelocity();
			velocity[1] = 0;
			speed = velocity.Length();
			if (speed > 0.8)
				return velocity;
		}

		return coverSpot - body.GetOrigin();
	}

	// The pair's contact is over. The lead is the rally, and the push waits.
	protected void MarkRegroup(AIAgent agent)
	{
		if (!agent || IsTakeCover() || !m_mPairOf.Contains(agent))
			return;

		int index = m_mPairOf.Get(agent);
		if (index < 0 || index >= m_aPairs.Count())
			return;

		KK_AttackPair pair = m_aPairs[index];
		if (!pair)
			return;

		pair.m_bRegroup = true;
		pair.m_fFirstStopAt = 0;
		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();
		pair.m_fRegroupSince = now;
	}

	// True while this pair is still forming on its lead. A man still in
	// contact keeps the fight. Everyone else runs to a side slot beside
	// the man farthest along the push, and he waits there.
	protected bool FormPair(KK_AttackPair pair, float now)
	{
		if (!pair || !pair.m_bRegroup || IsTakeCover())
			return false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (SoldierContact(agent))
			{
				DropFormLock(pair);
				return true;
			}
		}

		// The resume hold is still using this cover. Stripping it here
		// makes the next pass pick a new spot, and the two fight every tick.
		if (PairResumeWait(pair))
		{
			pair.m_fRegroupSince = now;
			return false;
		}

		// A window post sits off the lane. The rally has to get them out
		// before the waypoint step. A closed door, or a slot the navmesh
		// will not give them, must not hold that step forever.
		if (pair.m_fRegroupSince <= 0)
			pair.m_fRegroupSince = now;
		else if (now - pair.m_fRegroupSince >= STUCK_MS)
		{
			FinishRegroup(pair);
			return false;
		}

		AIAgent lead = PairLead(pair);
		if (!lead || !lead.GetControlledEntity())
		{
			FinishRegroup(pair);
			return false;
		}

		vector axis;
		vector right;
		BuildAxis(axis, right);
		vector leadPos = lead.GetControlledEntity().GetOrigin();
		float leadSide = MemberSide(pair, lead);
		bool waiting = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!CanFight(agent) || ServingTreatment(agent) || IsReleased(agent))
				continue;

			if (HoldHealOrCover(agent, MoverFor(agent), now))
				continue;

			IEntity body = agent.GetControlledEntity();
			if (!body)
				continue;

			if (SteerByPassage(agent, EMovementType.RUN, now))
			{
				waiting = true;
				continue;
			}

			RememberLeftCover(agent);
			ReleaseCoverPost(agent);
			m_mContactCover.Remove(agent);
			m_mContactWall.Remove(agent);
			m_mContactKind.Remove(agent);
			m_mContactOrder.Remove(agent);
			ClearBarrelBackoffState(agent);
			bool wasSprinting = KK_GarrisonHold.IsBoundSprint(agent) || KK_GarrisonHold.IsCoverScramble(body);
			KK_GarrisonHold.SetCoverScramble(body, false);
			KK_GarrisonHold.SetCoverSnap(body, false);
			KK_GarrisonHold.SetBoundSprint(agent, false);

			vector slot = leadPos;
			if (agent != lead)
				slot = leadPos + (right * (MemberSide(pair, agent) - leadSide));

			slot[1] = body.GetOrigin()[1];
			slot = OnNavmesh(slot);

			if (FlatDistance(body.GetOrigin(), slot) > STEP_REACH)
			{
				waiting = true;
				if (PassageHandlesDoors())
				{
					if (PassageDoorWait(agent))
					{
						if (wasSprinting && !KK_GarrisonHold.HealHolding(agent))
							KK_GarrisonHold.RaiseAfterSprint(agent);
						continue;
					}
				}
				else
				{
					IEntity door;
					if (m_mDoors.Contains(agent))
						door = m_mDoors.Get(agent);

					if (KK_DoorAssist.Handle(agent, slot, door))
					{
						m_mDoors.Set(agent, door);
						KK_AgentMove.SetWantedSpeed(agent, EMovementType.WALK);
						if (wasSprinting && !KK_GarrisonHold.HealHolding(agent))
							KK_GarrisonHold.RaiseAfterSprint(agent);
						ApplyWeaponForSpeed(agent, EMovementType.WALK);
						continue;
					}

					m_mDoors.Set(agent, door);
				}
				// The rally was still a low-priority move. A leftover
				// attack kept the body, so he stood or crept. Reassert
				// the jog every pass, not only when the order is reissued.
				KK_AgentMove.SetWantedSpeed(agent, EMovementType.RUN);
				if (EngagePlantHolds(agent))
					continue;

				bool due = !m_mRegroupAt.Contains(agent) ||
					now - m_mRegroupAt.Get(agent) >= KK_AgentMove.REISSUE_INTERVAL_MS;
				if (due)
				{
					KK_GarrisonHold.LeanToward(agent, vector.Zero);
					SetCrouch(agent, false);
					if (
						!KK_AgentMove.Issue(
							this,
							m_Group,
							agent,
							slot,
							m_mSoloHandlers,
							KK_AgentMove.EnterBuildingPriorityLevel(),
							EMovementType.RUN
						) ||
						EngagePlantHolds(agent)
					)
						continue;

					m_mRegroupAt.Set(agent, now);
				}

				// Stand him before raising the rifle, since stance changes lower it.
				FreeAdvanceFeet(agent);
				if (wasSprinting && !KK_GarrisonHold.HealHolding(agent))
					KK_GarrisonHold.RaiseAfterSprint(agent);
				ApplyWeaponForSpeed(agent, EMovementType.RUN);
				continue;
			}

			if (!m_mRegroupAt.Contains(agent) || m_mRegroupAt.Get(agent) >= 0)
			{
				KK_GarrisonHold.LockSprintMove(body, false);
				KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
				if (!KK_GarrisonHold.HealHolding(agent))
				{
					SetContactStance(agent, ECharacterStance.STAND);
					SetCrouch(agent, false);
				}
				m_mRegroupAt.Set(agent, -1);
			}

			if (!EngagePlantHolds(agent))
			{
				if (wasSprinting && !KK_GarrisonHold.HealHolding(agent))
					KK_GarrisonHold.RaiseAfterSprint(agent);
				ApplyWeaponForSpeed(agent, EMovementType.IDLE);
			}
		}

		if (waiting)
			return true;

		FinishRegroup(pair);
		return false;
	}

	// The form jog refuses a combat strafe. A bound sprint keeps its own lock.
	protected void DropFormLock(notnull KK_AttackPair pair)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || KK_GarrisonHold.IsBoundSprint(agent))
				continue;

			IEntity body = agent.GetControlledEntity();
			if (body)
				KK_GarrisonHold.LockSprintMove(body, false);
		}
	}

	protected void FinishRegroup(notnull KK_AttackPair pair)
	{
		DropFormLock(pair);
		pair.m_bRegroup = false;
		pair.m_fRegroupSince = 0;
		pair.m_bHasGoal = false;
		pair.m_bPaused = false;
		pair.m_fFirstStopAt = 0;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent)
				continue;

			m_mRegroupAt.Remove(agent);
			KK_AttackMover mover = MoverFor(agent);
			mover.m_bHasGoal = false;
			mover.m_bPaused = false;
		}
	}

	// Farthest along the push. Men who are down or in treatment are not the lead.
	protected AIAgent PairLead(notnull KK_AttackPair pair)
	{
		vector axis = AdvanceAxis();
		AIAgent lead = null;
		float best = 0;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!CanFight(agent) || ServingTreatment(agent) || !agent.GetControlledEntity())
				continue;

			float along = vector.Dot(agent.GetControlledEntity().GetOrigin() - m_vOrigin, axis);
			if (!lead || along > best)
			{
				lead = agent;
				best = along;
			}
		}

		return lead;
	}

	// A living target, a heard shot, or an engage contact. Once he has
	// gone the out-of-sight time without seeing that target, the push
	// starts again. Take cover keeps its own plant and does not come through here.
	protected bool SoldierContact(AIAgent agent)
	{
		if (!agent || IsTakeCover() || !KK_GarrisonHold.AttackEngageEnabled())
			return false;

		IEntity body = agent.GetControlledEntity();
		bool firedAt = body && KK_GarrisonHold.FiredAt(body);
		IEntity spottedEnemy;
		vector spottedAim;
		bool spottedAhead = body && KK_GarrisonHold.SpottedInForwardCone(
			body,
			body.GetTransformAxis(2),
			0.2,
			COVER_PATH_THREAT_RANGE,
			spottedEnemy,
			spottedAim
		);

		bool contact = HasCombatTarget(agent);
		if (!contact && KK_GarrisonHold.PerceivedFireActive(agent))
			contact = true;
		if (!contact && KK_GarrisonHold.EngageContactOpen(agent))
			contact = true;
		if (!contact && (firedAt || spottedAhead))
			contact = true;

		if (!contact)
		{
			m_mSeenAt.Remove(agent);
			return false;
		}

		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();

		if (SeesCurrentTarget(agent) || firedAt || spottedAhead)
		{
			m_mSeenAt.Set(agent, now);
			return true;
		}

		if (!m_mSeenAt.Contains(agent))
			m_mSeenAt.Set(agent, now);

		return now - m_mSeenAt.Get(agent) < OutOfSightMs();
	}

	protected bool SeesCurrentTarget(AIAgent agent)
	{
		if (!agent)
			return false;

		IEntity body = agent.GetControlledEntity();
		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(agent);
		if (!body || !soldier || !soldier.m_UtilityComponent || !soldier.m_UtilityComponent.m_CombatComponent)
			return false;

		BaseTarget target = soldier.m_UtilityComponent.m_CombatComponent.GetCurrentTarget();
		if (!KK_GarrisonHold.IsLivingTarget(target))
			return false;

		return KK_GarrisonHold.SeesTarget(body, target);
	}

	protected float OutOfSightMs()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		float seconds = 8;
		if (mode)
			seconds = mode.KK_GetOutOfSight();

		return Math.Max(seconds, 0) * 1000;
	}

	// Someone in this pair is engaging. The other pairs keep their lanes.
	protected bool PairEngaging(KK_AttackPair pair)
	{
		if (!pair)
			return false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (SoldierContact(agent))
				return true;
		}

		return false;
	}

	// Engaging, or still inside the pause after that fight ended.
	protected bool PairStays(KK_AttackPair pair)
	{
		return PairEngaging(pair) || PairResumeWait(pair);
	}

	protected bool PairResumeWait(KK_AttackPair pair)
	{
		return pair && pair.m_bWasEngaging && pair.m_fResumeAt > 0;
	}

	// Starts the resume clock on the frame a pair stops engaging.
	// A pair that was never in the fight is not held.
	protected void NotePairResume(float now)
	{
		if (IsTakeCover() || !KK_GarrisonHold.AttackEngageEnabled())
			return;

		float wait = ResumeMs();

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			if (PairEngaging(pair))
			{
				if (!pair.m_bWasEngaging && SCR_BaseGameMode.KK_LogEnabled())
					PrintFormat("KK: Attack pair %1 engaging, step waits", pair.m_iIndex);

				pair.m_bWasEngaging = true;
				pair.m_fResumeAt = 0;
				continue;
			}

			if (!pair.m_bWasEngaging)
				continue;

			if (wait <= 0)
			{
				if (SCR_BaseGameMode.KK_LogEnabled())
					PrintFormat("KK: Attack pair %1 contact ended, stepping again", pair.m_iIndex);

				pair.m_bWasEngaging = false;
				pair.m_fResumeAt = 0;
				continue;
			}

			if (pair.m_fResumeAt <= 0)
			{
				pair.m_fResumeAt = now;
				if (SCR_BaseGameMode.KK_LogEnabled())
				{
					PrintFormat(
						"KK: Attack pair %1 contact ended, resume in %2s",
						pair.m_iIndex,
						wait / 1000
					);
				}
			}

			if (now - pair.m_fResumeAt >= wait)
			{
				if (SCR_BaseGameMode.KK_LogEnabled())
					PrintFormat("KK: Attack pair %1 resume wait finished", pair.m_iIndex);

				pair.m_bWasEngaging = false;
				pair.m_fResumeAt = 0;
			}
		}
	}

	protected float ResumeMs()
	{
		if (!m_AttackWaypoint)
			return 2000;

		return m_AttackWaypoint.GetPairResume() * 1000;
	}

	protected void HoldResumePair(notnull KK_AttackPair pair, float now)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity() || IsReleased(agent))
				continue;

			if (ServingTreatment(agent))
				continue;

			if (HoldHealOrCover(agent, MoverFor(agent), now))
				continue;

			UseCoverHold(agent, now);
		}
	}

	// True when every pair still short of the point is engaging. They hold.
	// A pair that is clear is handed the bound instead.
	protected bool EngagingPairsHold(float now)
	{
		if (IsTakeCover() || !KK_GarrisonHold.AttackEngageEnabled())
		{
			m_bLoggedAllEngaging = false;
			return false;
		}

		bool any = false;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair || !PairAlive(pair) || PairAtTarget(pair))
				continue;

			any = true;
			if (PairStays(pair))
				continue;

			KK_AttackPair current = PairAt(m_iRunner);
			if (!current || !PairAlive(current) || PairAtTarget(current) || PairStays(current))
			{
				int free = NextFreeRunner(m_iRunner);
				if (free >= 0)
					m_iRunner = free;
			}

			m_bLoggedAllEngaging = false;
			return false;
		}

		if (!any)
		{
			m_bLoggedAllEngaging = false;
			return false;
		}

		if (!m_bLoggedAllEngaging && SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: Attack every pair is engaging, bounds wait");

		m_bLoggedAllEngaging = true;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair || !PairAlive(pair) || PairAtTarget(pair))
				continue;

			HoldEngagingPair(pair, now);
		}

		return true;
	}

	protected void HoldEngagingPair(notnull KK_AttackPair pair, float now)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity() || IsReleased(agent))
				continue;

			if (ServingTreatment(agent))
				continue;

			if (HoldHealOrCover(agent, MoverFor(agent), now))
				continue;

			ReleaseCoverHold(agent);
			if (HoldContactCover(agent, now))
				continue;

			UseCoverHold(agent, now);
		}
	}

	// The pair stopped engaging. Drop the cover plant once.
	protected void ReleaseEngagingPair(notnull KK_AttackPair pair, float now)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			HoldContactCover(agent, now);
			DropPairCover(agent);
		}
	}

	protected void DropPairCover(AIAgent agent)
	{
		if (!agent || SoldierContact(agent) || !m_mContactCover.Contains(agent))
			return;

		RememberLeftCover(agent);
		ReleaseCoverPost(agent);
		m_mContactCover.Remove(agent);
		m_mContactWall.Remove(agent);
		m_mContactKind.Remove(agent);
		m_mContactOrder.Remove(agent);
		ClearBarrelBackoffState(agent);
		KK_GarrisonHold.LeanToward(agent, vector.Zero);
		KK_AttackMover mover = MoverFor(agent);
		mover.m_bHasGoal = false;
		mover.m_bPaused = false;
	}

	// Along the push, the front of the rearmost pair that is engaging.
	// No engaging pair means the gap is not in force.
	protected bool HeldCap(out float cap)
	{
		cap = 0;
		if (IsTakeCover() || !KK_GarrisonHold.AttackEngageEnabled())
			return false;

		vector axis = AdvanceAxis();
		bool any = false;
		float rear = 0;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!PairEngaging(pair))
				continue;

			float front;
			if (!PairFront(pair, axis, front))
				continue;

			if (!any || front < rear)
				rear = front;

			any = true;
		}

		if (!any)
			return false;

		cap = rear + DeviationLimit();
		return true;
	}

	protected float DeviationLimit()
	{
		float gap = 40;
		if (m_AttackWaypoint)
			gap = m_AttackWaypoint.GetPairGap();

		return Math.Max(gap, StepLength());
	}

	protected bool PairFront(notnull KK_AttackPair pair, vector axis, out float front)
	{
		front = 0;
		bool any = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!CanFight(agent) || !agent.GetControlledEntity())
				continue;

			float along = vector.Dot(agent.GetControlledEntity().GetOrigin() - m_vOrigin, axis);
			if (!any || along > front)
				front = along;

			any = true;
		}

		return any;
	}

	protected bool BeyondHeld(vector position)
	{
		float cap;
		if (!HeldCap(cap))
			return false;

		vector axis = AdvanceAxis();
		return vector.Dot(position - m_vOrigin, axis) >= cap - STEP_REACH;
	}

	// True when every man who can still fight is already at the gap.
	protected bool PairBeyondHeld(KK_AttackPair pair)
	{
		if (!pair)
			return false;

		bool any = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!CanFight(agent) || !agent.GetControlledEntity())
				continue;

			any = true;
			if (!BeyondHeld(agent.GetControlledEntity().GetOrigin()))
				return false;
		}

		return any;
	}

	// Pull a step back onto the gap. False when he is already there.
	protected bool ClampStep(vector from, out vector goal)
	{
		float cap;
		if (!HeldCap(cap))
			return true;

		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
			return true;

		float goalAlong = vector.Dot(goal - m_vOrigin, axis);
		if (goalAlong > cap)
			goal = goal + (axis * (cap - goalAlong));

		if (vector.Dot(from - m_vOrigin, axis) >= cap - STEP_REACH)
			return false;

		return FlatDistance(from, goal) > STEP_REACH;
	}

	protected bool DeviationHolds(notnull AIAgent agent, notnull KK_AttackMover mover)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return false;

		if (!BeyondHeld(body.GetOrigin()))
		{
			if (mover.m_bDeviationHold)
			{
				mover.m_bDeviationHold = false;
				mover.m_bPaused = false;
				mover.m_bHasGoal = false;
			}

			return false;
		}

		DeviationStop(agent, mover);
		return true;
	}

	protected void DeviationStop(notnull AIAgent agent, notnull KK_AttackMover mover)
	{
		if (mover.m_bDeviationHold)
			return;

		StopAdvanceAgent(agent);
		mover.m_bDeviationHold = true;
		mover.m_bHasGoal = false;
		mover.m_bPaused = true;

		if (SCR_BaseGameMode.KK_LogEnabled())
		{
			PrintFormat(
				"KK: Attack %1 held, the next step would leave an engaging pair behind",
				SoldierName(agent)
			);
		}
	}

	// Engaging pairs keep the fight. Pairs at the gap wait on their lane.
	protected void HoldGap(float now)
	{
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair || !PairAlive(pair) || PairAtTarget(pair))
				continue;

			if (PairEngaging(pair))
			{
				HoldEngagingPair(pair, now);
				continue;
			}

			HoldForOverwatch(pair, now);
			LookDownLane(pair);
		}
	}

	// Advance and bound. While he has contact, the waypoint step waits.
	// He runs to the nearest cover toward the threat and shoots from it.
	// True when that hold is his move this pass.
	protected bool HoldContactCover(AIAgent agent, float now)
	{
		if (agent && HoldSelfHeal(agent, MoverFor(agent), now))
			return true;

		if (!SoldierContact(agent))
		{
			if (agent && m_WasContact.Contains(agent))
			{
				m_WasContact.RemoveItem(agent);
				RememberLeftCover(agent);
				ReleaseCoverPost(agent);
				m_mContactCover.Remove(agent);
				m_mContactWall.Remove(agent);
				m_mContactKind.Remove(agent);
				m_mContactOrder.Remove(agent);
				m_mCoverDetourAt.Remove(agent);
				m_mCoverDetourCool.Remove(agent);
				m_mCoverStillAt.Remove(agent);
				m_mCoverPathWaitAt.Remove(agent);
				m_mCoverPathWaitSpot.Remove(agent);
				m_mReturnFireSince.Remove(agent);
				m_mShotCoverAt.Remove(agent);
				m_mShotSearchAt.Remove(agent);
				m_CoverRotating.RemoveItem(agent);
				m_BarrelStand.RemoveItem(agent);
				ClearBarrelBackoffState(agent);
				if (agent.GetControlledEntity())
				{
					KK_GarrisonHold.SetCoverScramble(agent.GetControlledEntity(), false);
					KK_GarrisonHold.SetCoverSnap(agent.GetControlledEntity(), false);
					KK_GarrisonHold.ReleaseEngageFeet(agent);
				}
				KK_GarrisonHold.LeanToward(agent, vector.Zero);
				KK_AttackMover mover = MoverFor(agent);
				mover.m_bHasGoal = false;
				mover.m_bPaused = false;
				MarkRegroup(agent);
			}

			return false;
		}

		if (agent)
			m_WasContact.Insert(agent);

		return UseCoverHold(agent, now);
	}

	// Nearest solid cover, then the crouch, prone, and corner lean.
	// Contact on the way and the hold at the destination both use this.
	protected bool UseCoverHold(AIAgent agent, float now)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return true;

		if (HoldSelfHeal(agent, MoverFor(agent), now))
			return true;

		if (SteerByPassage(agent, EMovementType.RUN, now))
			return true;

		// A dry gun cannot take the shoot-first plant. Keep him pinned if
		// he is already in cover; SteerAttackReload unpins him only when it
		// actually moves him to better reload cover.
		if (KK_GarrisonHold.CannotShoot(body))
		{
			KK_GarrisonHold.ReleaseEngageFeet(agent);
			KK_GarrisonHold.PressPerceivedEnemy(agent);
			return true;
		}

		// The jog locked the combat steer. Cover and the plant need it.
		KK_GarrisonHold.LockSprintMove(body, false);

		vector spot;
		bool have = m_mContactCover.Contains(agent);
		vector wall;
		int kind = 0;
		if (have)
		{
			spot = m_mContactCover.Get(agent);
			if (m_mContactWall.Contains(agent))
				wall = m_mContactWall.Get(agent);
			if (m_mContactKind.Contains(agent))
				kind = m_mContactKind.Get(agent);

			// A blocked lane is a reason to leave cover he is already on.
			// While he is still going there, the spot stays.
			if (
				FlatDistance(body.GetOrigin(), spot) <= CoverStick() &&
				KK_GarrisonHold.EngageLaneBlocked(agent, COVER_LANE_STUCK_MS)
			)
			{
				RememberLeftCover(agent);
				ReleaseCoverPost(agent);
				m_mContactCover.Remove(agent);
				m_mContactWall.Remove(agent);
				m_mContactKind.Remove(agent);
				m_mContactOrder.Remove(agent);
				KK_GarrisonHold.ClearEngageLaneBlock(agent);
				m_BarrelStand.RemoveItem(agent);
				ClearBarrelBackoffState(agent);
				have = false;
			}
		}

		if (!have)
		{
			float shotAway = 0;
			if (FreshLandedShot(agent, body))
				shotAway = COVER_SHOT_AWAY;

			bool missCool = shotAway <= 0 &&
				m_mCoverMissAt.Contains(agent) &&
				now - m_mCoverMissAt.Get(agent) < COVER_MISS_COOLDOWN_MS;

			bool picked = !missCool && PickFreshCover(agent, body, spot, wall, kind, shotAway);
			if (picked)
			{
				m_mCoverMissAt.Remove(agent);
				m_mContactCover.Set(agent, spot);
				m_mContactWall.Set(agent, wall);
				m_mContactKind.Set(agent, kind);
				BindCoverPost(agent);
				m_BarrelStand.RemoveItem(agent);
				ClearBarrelBackoffState(agent);
				have = true;

				if (SCR_BaseGameMode.KK_LogEnabled())
				{
					PrintFormat(
						"KK: Attack %1 cover kind %2 at %3 toward %4",
						SoldierName(agent),
						kind,
						spot,
						CoverSeekName()
					);
				}
			}
			else if (!missCool)
			{
				m_mCoverMissAt.Set(agent, now);
			}
		}

		float gap = 999;
		if (have)
			gap = FlatDistance(body.GetOrigin(), spot);
		// The combat move toward cover is not an arrival. The spot stays
		// until the route to it is ready, or the wait times out.
		bool pathReady = have && KK_GarrisonHold.CoverSprintPathReady(body, spot);
		bool waitingForPath = have && !pathReady && gap > COVER_SNAP_REACH;
		if (!waitingForPath)
		{
			m_mCoverPathWaitAt.Remove(agent);
			m_mCoverPathWaitSpot.Remove(agent);
		}
		bool withinStick = have && gap <= CoverStick();
		bool clearToSpot = withinStick &&
			!KK_AgentMove.CrossingObstacle(agent) &&
			!ObstacleBetweenCover(body, spot);
		bool held = clearToSpot &&
			m_mContactOrder.Contains(agent) &&
			m_mContactOrder.Get(agent) < 0;
		bool stoppedAtCover = !waitingForPath &&
			clearToSpot &&
			!held &&
			m_mContactOrder.Contains(agent) &&
			m_mContactOrder.Get(agent) >= 0 &&
			now - m_mContactOrder.Get(agent) >= COVER_SNAP_SETTLE_MS &&
			(FlatSpeed(agent) <= COVER_SNAP_STOP || KK_GarrisonHold.CoverSnapDone(body));
		bool planted = !have || (gap <= COVER_SNAP_REACH && !KK_AgentMove.CrossingObstacle(agent)) || held || stoppedAtCover;
		// In the open, cover outranks the attack unless he still owes a
		// short burst or the enemy is on top of him. A rotate already
		// chosen is not that choice again. At the spot, the attack can
		// have him.
		// A close man stops the cover sprint even if a rotate was already chosen.
		IEntity closeEnemy;
		vector closeAim;
		bool closeThreat = KK_GarrisonHold.SpottedWithinAttackClose(body, closeEnemy, closeAim);
		bool shootFirst = !planted &&
			(
				closeThreat ||
				(!m_CoverRotating.Contains(agent) && ShotBeforeCover(agent, body, now))
			);
		if (ContinueBarrelBackoff(agent, body, now, spot, have))
			return true;

		// A hit while planted still leaves. While he is still running,
		// the same hit keeps this cover if the rest of the path ends
		// behind it from the shooter. A new search starts only when
		// that finish would leave him exposed or the route turns at him.
		bool shotLeave = false;
		if (have && !waitingForPath && FreshLandedShot(agent, body))
		{
			if (planted)
				shotLeave = true;
			else
				shotLeave = !CoverRunWorthFinishing(body, spot);
		}
		if (!waitingForPath && ((planted && CoverLeaveDue(agent, body, now, kind)) || shotLeave))
		{
			vector leftSpot = spot;
			vector leftWall = wall;
			int leftKind = kind;
			bool hadSpot = have;
			bool hadPost = m_mPostIndex.Contains(agent);
			int oldPost = -1;
			BaseBuilding oldBuilding;
			if (hadPost)
			{
				oldPost = m_mPostIndex.Get(agent);
				oldBuilding = m_mPostBuilding.Get(agent);
				ReleaseCoverPost(agent);
			}
			if (hadSpot)
			{
				RememberLeftCover(agent);
				m_mContactCover.Remove(agent);
				m_mContactWall.Remove(agent);
				m_mContactKind.Remove(agent);
				m_mContactOrder.Remove(agent);
				ClearBarrelBackoffState(agent);
				m_bSkipCover = true;
				m_vSkipCover = leftSpot;
			}
			m_mCoverHold.Remove(agent);
			int minKind = 0;
			float reach = 0;
			float away = 0;
			if (shotLeave)
			{
				away = COVER_SHOT_AWAY;
				reach = 24;
			}
			else if (leftKind < 3)
			{
				minKind = leftKind + 1;
				reach = 40;
			}
			bool shifted = PickContactCover(body, spot, wall, kind, minKind, reach, SeekCoverTowardPoint(), away);
			if (!shifted && shotLeave && away > 0)
				shifted = PickContactCover(body, spot, wall, kind, minKind, reach, SeekCoverTowardPoint(), 0);
			m_bSkipCover = false;
			if (!shifted)
			{
				kind = leftKind;
				if (hadSpot)
				{
					spot = leftSpot;
					wall = leftWall;
					m_mContactCover.Set(agent, spot);
					m_mContactWall.Set(agent, wall);
					m_mContactKind.Set(agent, kind);
					m_mContactOrder.Set(agent, -1);
				}
				if (hadPost)
					ReserveCoverPost(agent, oldBuilding, oldPost);
				m_mCoverHold.Set(agent, now);
			}
			else
			{
				m_mContactCover.Set(agent, spot);
				m_mContactWall.Set(agent, wall);
				m_mContactKind.Set(agent, kind);
				BindCoverPost(agent);
				have = true;
				gap = FlatDistance(body.GetOrigin(), spot);
				planted = gap <= COVER_SNAP_REACH;
				if (!planted)
				{
					m_CoverRotating.Insert(agent);
					m_BarrelStand.RemoveItem(agent);
					ClearBarrelBackoffState(agent);
				}
			}
		}

		bool ordered = m_mContactOrder.Contains(agent);
		if (planted)
		{
			if (!ordered || m_mContactOrder.Get(agent) >= 0)
			{
				CancelAgent(agent);
				StopAdvanceAgent(agent);
				KK_GarrisonHold.BrakeToZero(body);
				m_mContactOrder.Set(agent, -1);
				if (!m_mCoverHold.Contains(agent))
					m_mCoverHold.Set(agent, now);
			}
			else if (FlatSpeed(agent) > 0.15)
			{
				CancelAgent(agent);
				KK_GarrisonHold.BrakeToZero(body);
			}

			// A wall gets a crouch. Open ground gets prone, unless that
			// low line cannot reach the threat and a standing one can.
			KK_GarrisonHold.SetCoverScramble(body, false);
			KK_GarrisonHold.SetCoverApproach(body, false);
			KK_GarrisonHold.SetCoverSnap(body, false);
			KK_GarrisonHold.SetPinned(body, true);
			m_CoverRotating.RemoveItem(agent);
			// The open-ground burst must not stay locked for the whole fight.
			// While it does, the rotate clock never advances.
			KK_GarrisonHold.ReleaseEngageFeet(agent);
			ApplyWeaponForSpeed(agent, EMovementType.IDLE);
			if (have)
			{
				if (CrouchBarrelBlocked(agent, body) || WeaponBarrelObstructed(body))
					SetContactStance(agent, ECharacterStance.STAND);
				else
					SetContactStance(agent, ECharacterStance.CROUCH);
				KK_GarrisonHold.LeanAlongWall(body, wall, CoverInterest(body));
			}
			else if (MustStandForShot(body) || WeaponBarrelObstructed(body))
			{
				SetContactStance(agent, ECharacterStance.STAND);
				KK_GarrisonHold.LeanToward(body, vector.Zero);
			}
			else
			{
				SetContactStance(agent, ECharacterStance.PRONE);
				KK_GarrisonHold.LeanToward(body, vector.Zero);
			}

			if (TryBarrelBackoffFromPlant(agent, body, now, wall, spot, have))
				return true;

			KK_GarrisonHold.PressPerceivedEnemy(agent);
			return true;
		}

		KK_GarrisonHold.LeanToward(body, vector.Zero);
		m_mCoverHold.Remove(agent);

		// He shoots where he stands. The cover sprint is a move that
		// outranks attack, so it has to be cancelled or he runs through
		// the man in front of him.
		if (shootFirst && !m_BarrelBackoff.Contains(agent))
		{
			KK_GarrisonHold.SetCoverScramble(body, false);
			KK_GarrisonHold.SetCoverApproach(body, false);
			KK_GarrisonHold.SetCoverSnap(body, false);
			KK_GarrisonHold.SetBoundSprint(body, false);
			KK_GarrisonHold.LockSprintMove(body, false);
			KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
			KK_GarrisonHold.PlantForContact(body);
			ApplyWeaponForSpeed(agent, EMovementType.IDLE);
			KK_GarrisonHold.RaiseAfterSprint(agent);
			KK_GarrisonHold.PressPerceivedEnemy(agent);
			// Keep the cover move queued so the route can finish while he shoots.
			if (have)
			{
				if (OpenCoverDoor(agent, spot))
					return true;

				KK_GarrisonHold.SetCoverSprintGoal(body, spot);
				vector shootGoal = KK_AgentMove.PastObstacle(m_Group, body, spot);
				KK_GarrisonHold.SetCoverMoveGoal(body, shootGoal);
				if (
					!m_mContactOrder.Contains(agent) &&
					KK_AgentMove.Issue(
						this,
						m_Group,
						agent,
						spot,
						m_mSoloHandlers,
						KK_AgentMove.EnterBuildingPriorityLevel(),
						EMovementType.SPRINT
					)
				)
					m_mContactOrder.Set(agent, now);
			}
			return true;
		}

		// Close to the cover spot with no fence/wall still in the way: drop out
		// of the sprint and hand the final step to a tactical combat move so he
		// settles onto the exact spot. He stays standing for that step. The
		// crouch waits until he has planted, or a run stands him and the next
		// pass crouches him again.
		bool nearCover = clearToSpot;
		bool wasScramble = KK_GarrisonHold.IsCoverScramble(body);
		EMovementType coverMoveSpeed = EMovementType.SPRINT;
		if (nearCover)
		{
			m_mCoverDetourAt.Remove(agent);
			m_mCoverStillAt.Remove(agent);
			if (gap > 1.8)
				coverMoveSpeed = EMovementType.RUN;
			else
				coverMoveSpeed = EMovementType.WALK;

			KK_GarrisonHold.SetCoverScramble(body, false);
			KK_GarrisonHold.ClearSprintLook(body);
			KK_GarrisonHold.LockSprintMove(body, false);
			KK_GarrisonHold.ReleaseEngageFeet(agent);
			KK_GarrisonHold.SetPinned(body, false);
			KK_GarrisonHold.SetCoverApproach(body, true);
			SetContactStance(agent, ECharacterStance.STAND);
			ApplyWeaponForSpeed(agent, coverMoveSpeed);
			KK_AgentMove.SetWantedSpeed(agent, coverMoveSpeed);
			KK_GarrisonHold.SnapToCover(
				body,
				spot,
				CoverInterest(body),
				gap,
				ECharacterStance.STAND
			);
		}
		else
		{
			IEntity pathEnemy;
			vector pathAim;
			float travelSpeed;
			CoverTravelDir(body, spot, travelSpeed);

			// Stuck / unreachable cover spot: if standing still for 4s while
			// trying to reach cover (and not mid-climb), abandon this spot and
			// pick another (or plant and fight with rifle raised).
			if (have && !waitingForPath && travelSpeed <= 0.25 && !KK_AgentMove.CrossingObstacle(agent))
			{
				if (!m_mCoverStillAt.Contains(agent))
				{
					m_mCoverStillAt.Set(agent, now);
				}
				else if (now - m_mCoverStillAt.Get(agent) >= COVER_STUCK_ABORT_MS)
				{
					m_mCoverStillAt.Remove(agent);
					m_mCoverDetourAt.Remove(agent);
					RememberLeftCover(agent);
					ReleaseCoverPost(agent);
					m_mContactCover.Remove(agent);
					m_mContactWall.Remove(agent);
					m_mContactKind.Remove(agent);
					m_mContactOrder.Remove(agent);
					m_CoverRotating.RemoveItem(agent);
					ClearBarrelBackoffState(agent);

					vector altSpot;
					vector altWall;
					int altKind;
					m_bSkipCover = true;
					m_vSkipCover = spot;
					bool altPicked = PickContactCover(
						body,
						altSpot,
						altWall,
						altKind,
						0,
						0,
						SeekCoverTowardPoint(),
						0,
						true
					);
					m_bSkipCover = false;

					if (altPicked)
					{
						spot = altSpot;
						wall = altWall;
						kind = altKind;
						m_mContactCover.Set(agent, spot);
						m_mContactWall.Set(agent, wall);
						m_mContactKind.Set(agent, kind);
						BindCoverPost(agent);
						ordered = false;
						wasScramble = false;
						CoverTravelDir(body, spot, travelSpeed);

						if (SCR_BaseGameMode.KK_LogEnabled())
							PrintFormat("KK: Attack %1 stuck going to cover, repicked %2", SoldierName(agent), spot);
					}
					else
					{
						m_mCoverMissAt.Set(agent, now);
						KK_GarrisonHold.SetCoverScramble(body, false);
						KK_GarrisonHold.SetCoverApproach(body, false);
						KK_GarrisonHold.SetCoverSnap(body, false);
						KK_GarrisonHold.SetBoundSprint(body, false);
						KK_GarrisonHold.LockSprintMove(body, false);
						CancelAgent(agent);
						KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
						KK_GarrisonHold.PlantForContact(body);
						ApplyWeaponForSpeed(agent, EMovementType.IDLE);
						if (!KK_GarrisonHold.EngageHoldWeapon(body))
							SetWeapon(agent, true);
						KK_GarrisonHold.PressPerceivedEnemy(agent);
						return true;
					}
				}
			}
			else
			{
				m_mCoverStillAt.Remove(agent);
			}

			coverMoveSpeed = EMovementType.SPRINT;

			if (have)
			{
				KK_GarrisonHold.SetCoverSprintGoal(body, spot);
				KK_GarrisonHold.SetCoverMoveGoal(body, KK_AgentMove.PastObstacle(m_Group, body, spot));
			}

			vector routeDir;
			bool haveRoute = have && KK_GarrisonHold.CoverSprintPathDir(body, spot, routeDir);
			bool threatInPath = haveRoute && KK_GarrisonHold.SpottedInForwardCone(
				body,
				routeDir,
				COVER_PATH_THREAT_DOT,
				COVER_PATH_THREAT_RANGE,
				pathEnemy,
				pathAim
			);

			// Abort only when the path itself keeps going straight at a known threat.
			// An angled route stays on this cover.
			bool detourCool =
				m_mCoverDetourCool.Contains(agent) &&
				now - m_mCoverDetourCool.Get(agent) < COVER_DETOUR_COOLDOWN_MS;
			bool movingTowardThreat = false;
			if (!waitingForPath && !detourCool && haveRoute)
			{
				vector detourThreat;
				bool hasDetourThreat = false;
				if (threatInPath && pathEnemy)
				{
					detourThreat = pathEnemy.GetOrigin();
					hasDetourThreat = true;
				}
				else
				{
					hasDetourThreat = CoverThreat(body, detourThreat);
				}

				if (hasDetourThreat)
				{
					vector toDetourThreat = detourThreat - body.GetOrigin();
					toDetourThreat[1] = 0;
					float detourDist = toDetourThreat.Length();
					if (detourDist > 0.5 && detourDist <= COVER_DETOUR_ABORT_RANGE)
					{
						vector moveNorm = routeDir;
						moveNorm[1] = 0;
						if (moveNorm.Length() > 0.1)
						{
							moveNorm.Normalize();
							toDetourThreat.Normalize();
							movingTowardThreat = vector.Dot(moveNorm, toDetourThreat) >= COVER_DETOUR_ABORT_DOT;
						}
					}
				}
			}

			if (movingTowardThreat)
			{
				if (!m_mCoverDetourAt.Contains(agent))
				{
					m_mCoverDetourAt.Set(agent, now);
				}
				else if (now - m_mCoverDetourAt.Get(agent) >= COVER_DETOUR_ABORT_MS)
				{
					m_mCoverDetourAt.Remove(agent);
					m_mCoverDetourCool.Set(agent, now);
					RememberLeftCover(agent);
					ReleaseCoverPost(agent);
					m_mContactCover.Remove(agent);
					m_mContactWall.Remove(agent);
					m_mContactKind.Remove(agent);
					m_mContactOrder.Remove(agent);
					m_CoverRotating.RemoveItem(agent);
					ClearBarrelBackoffState(agent);

					vector newSpot;
					vector newWall;
					int newKind;
					m_bSkipCover = true;
					m_vSkipCover = spot;
					bool repicked = PickContactCover(
						body,
						newSpot,
						newWall,
						newKind,
						0,
						0,
						SeekCoverTowardPoint(),
						0,
						true
					);
					m_bSkipCover = false;

					if (repicked)
					{
						spot = newSpot;
						wall = newWall;
						kind = newKind;
						m_mContactCover.Set(agent, spot);
						m_mContactWall.Set(agent, wall);
						m_mContactKind.Set(agent, kind);
						BindCoverPost(agent);
						ordered = false;
						threatInPath = KK_GarrisonHold.SpottedInForwardCone(
							body,
							spot - body.GetOrigin(),
							COVER_PATH_THREAT_DOT,
							COVER_PATH_THREAT_RANGE,
							pathEnemy,
							pathAim
						);

						if (SCR_BaseGameMode.KK_LogEnabled())
							PrintFormat("KK: Attack %1 aborted cover detour into threat, repicked %2", SoldierName(agent), spot);
					}
					else
					{
						m_mCoverMissAt.Set(agent, now);
						KK_GarrisonHold.SetCoverScramble(body, false);
						KK_GarrisonHold.SetCoverApproach(body, false);
						KK_GarrisonHold.SetCoverSnap(body, false);
						KK_GarrisonHold.SetBoundSprint(body, false);
						KK_GarrisonHold.LockSprintMove(body, false);
						CancelAgent(agent);
						KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
						KK_GarrisonHold.PlantForContact(body);
						ApplyWeaponForSpeed(agent, EMovementType.IDLE);
						if (!KK_GarrisonHold.EngageHoldWeapon(body))
							SetWeapon(agent, true);
						KK_GarrisonHold.PressPerceivedEnemy(agent);
						return true;
					}
				}
			}
			else
			{
				m_mCoverDetourAt.Remove(agent);
			}

			KK_GarrisonHold.SetCoverSprintGoal(body, spot);
			// Pathfinding needs a move before the route exists. Until
			// that route ends at this cover, he combat-moves toward the
			// spot with the rifle up. The sprint starts once the path
			// is there to steer on.
			if (!KK_GarrisonHold.CoverSprintPathReady(body, spot))
			{
				KK_GarrisonHold.SetCoverScramble(body, false);
				KK_GarrisonHold.SetCoverSnap(body, false);
				KK_GarrisonHold.SetBoundSprint(body, false);
				KK_GarrisonHold.LockSprintMove(body, false);
				KK_GarrisonHold.SetCoverApproach(body, true);
				SetContactStance(agent, ECharacterStance.STAND);
				ApplyWeaponForSpeed(agent, EMovementType.RUN);
				KK_GarrisonHold.RaiseAfterSprint(agent);
				if (!KK_GarrisonHold.EngageHoldWeapon(body))
					SetWeapon(agent, true);
				KK_GarrisonHold.ReleaseEngageFeet(agent);
				KK_GarrisonHold.PressPerceivedEnemy(agent);
				KK_AgentMove.SetWantedSpeed(agent, EMovementType.RUN);

				if (OpenCoverDoor(agent, spot))
					return true;

				bool sameSpot =
					m_mCoverPathWaitSpot.Contains(agent) &&
					vector.DistanceSq(m_mCoverPathWaitSpot.Get(agent), spot) < 0.01;
				if (!sameSpot || !m_mCoverPathWaitAt.Contains(agent))
				{
					m_mCoverPathWaitAt.Set(agent, now);
					m_mCoverPathWaitSpot.Set(agent, spot);
				}

				if (
					m_mCoverPathWaitAt.Contains(agent) &&
					now - m_mCoverPathWaitAt.Get(agent) >= COVER_PATH_WAIT_MS
				)
				{
					m_mCoverPathWaitAt.Remove(agent);
					m_mCoverPathWaitSpot.Remove(agent);
					RememberLeftCover(agent);
					ReleaseCoverPost(agent);
					m_mContactCover.Remove(agent);
					m_mContactWall.Remove(agent);
					m_mContactKind.Remove(agent);
					m_mContactOrder.Remove(agent);
					m_CoverRotating.RemoveItem(agent);
					ClearBarrelBackoffState(agent);
					m_bSkipCover = true;
					m_vSkipCover = spot;
					bool pathAlt = PickContactCover(
						body,
						spot,
						wall,
						kind,
						0,
						0,
						SeekCoverTowardPoint(),
						0,
						true
					);
					m_bSkipCover = false;
					if (pathAlt)
					{
						m_mContactCover.Set(agent, spot);
						m_mContactWall.Set(agent, wall);
						m_mContactKind.Set(agent, kind);
						BindCoverPost(agent);
						if (SCR_BaseGameMode.KK_LogEnabled())
							PrintFormat("KK: Attack %1 path wait timed out, repicked %2", SoldierName(agent), spot);
					}
					else
					{
						KK_GarrisonHold.SetCoverScramble(body, false);
						KK_GarrisonHold.PlantForContact(body);
						KK_GarrisonHold.PressPerceivedEnemy(agent);
						return true;
					}
				}

				vector pathGoal = KK_AgentMove.PastObstacle(m_Group, body, spot);
				KK_GarrisonHold.SetCoverMoveGoal(body, pathGoal);

				SCR_ChimeraAIAgent pathSoldier = SCR_ChimeraAIAgent.Cast(agent);
				if (pathSoldier && pathSoldier.m_UtilityComponent)
					KK_GarrisonHold.SteerToward(
						pathSoldier.m_UtilityComponent,
						pathGoal,
						CoverInterest(body)
					);

				bool pathOrdered = m_mContactOrder.Contains(agent);
				bool pathDue = !pathOrdered ||
					!MoveBehaviorActive(agent) ||
					(FlatSpeed(agent) <= 0.25 && now - m_mContactOrder.Get(agent) >= KK_AgentMove.REISSUE_INTERVAL_MS);
				if (pathDue &&
					KK_AgentMove.Issue(
						this,
						m_Group,
						agent,
						spot,
						m_mSoloHandlers,
						KK_AgentMove.EnterBuildingPriorityLevel(),
						EMovementType.RUN
					)
				)
					m_mContactOrder.Set(agent, now);

				return true;
			}

			KK_GarrisonHold.SetCoverSnap(body, false);
			KK_GarrisonHold.SetCoverScramble(body, true);
			KK_GarrisonHold.LockSprintMove(body, true);
			KK_GarrisonHold.ReleaseEngageFeet(agent);
			KK_GarrisonHold.SetPinned(body, false);
			KK_GarrisonHold.SetCoverApproach(body, true);
			SetContactStance(agent, ECharacterStance.STAND);
			// Facing the threat turns the dash into a backward walk. The
			// rifle comes down and the sprint is put back on every pass,
			// not only when the order is reissued.
			KK_GarrisonHold.ReleasePerceivedEnemy(body, false);
			KK_GarrisonHold.ReleaseCombatAim(agent);
			ApplyWeaponForSpeed(agent, EMovementType.SPRINT);
			// Look and body both go down the cover line. An enemy look
			// turns the dash into a strafe that will not sprint.
			KK_GarrisonHold.FaceCoverSprint(body);
			KK_AgentMove.SetWantedSpeed(agent, EMovementType.SPRINT);
		}

		if (OpenCoverDoor(agent, spot))
			return true;

		bool modeFlipped = wasScramble != KK_GarrisonHold.IsCoverScramble(body);
		bool stalledOrIdle = !MoveBehaviorActive(agent) || FlatSpeed(agent) <= 0.25;
		bool due = !ordered ||
			modeFlipped ||
			(stalledOrIdle && now - m_mContactOrder.Get(agent) >= KK_AgentMove.REISSUE_INTERVAL_MS);
		if (!due)
			return true;

		vector moveGoal = KK_AgentMove.PastObstacle(m_Group, body, spot);
		KK_GarrisonHold.SetCoverMoveGoal(body, moveGoal);
		if (
			KK_AgentMove.Issue(
				this,
				m_Group,
				agent,
				spot,
				m_mSoloHandlers,
				KK_AgentMove.EnterBuildingPriorityLevel(),
				coverMoveSpeed
			)
		)
		{
			m_mContactOrder.Set(agent, now);
			// The path around the wall is ready only after the move is issued.
			if (KK_GarrisonHold.IsCoverScramble(body))
				KK_GarrisonHold.FaceCoverSprint(body);
		}
		return true;
	}

	protected bool MoveBehaviorActive(AIAgent agent)
	{
		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(agent);
		if (!soldier || !soldier.m_UtilityComponent)
			return false;

		return SCR_AIMoveIndividuallyBehavior.Cast(
			soldier.m_UtilityComponent.GetCurrentAction()
		) != null;
	}

	// True while he should shoot before he moves. One man in the pair
	// does that for a short beat after contact. Anyone does it when the
	// enemy is close, or when he just left cover and re-acquired contact.
	protected bool ShotBeforeCover(AIAgent agent, IEntity body, float now)
	{
		if (!agent || !body)
			return false;

		if (!SeesCurrentTarget(agent))
			return false;

		vector threat;
		if (ContactThreat(body, threat) && FlatDistance(body.GetOrigin(), threat) <= CloseRange())
			return true;

		// Just left cover on lost contact: plant and fight instead of
		// ping-ponging back into cover, unless he just took a hit.
		if (
			m_mLeftCoverAt.Contains(agent) &&
			now - m_mLeftCoverAt.Get(agent) < CoverRecontactShootMs() &&
			!FreshLandedShot(agent, body)
		)
			return true;

		if (!IsReturnFireMan(agent))
			return false;

		if (!m_mReturnFireSince.Contains(agent))
			m_mReturnFireSince.Set(agent, now);

		return now - m_mReturnFireSince.Get(agent) < ReturnFireMs();
	}

	// The first man in the pair who can still fight. The others go to cover.
	protected bool IsReturnFireMan(AIAgent agent)
	{
		KK_AttackPair pair = PairOf(agent);
		if (!pair)
			return true;

		foreach (AIAgent other : pair.m_aAgents)
		{
			if (!CanFight(other))
				continue;

			return other == agent;
		}

		return true;
	}

	// Solid cover inside the take-cover radius. A building or other object
	// that blocks his chest beats a nearer road edge. The spot is on the
	// side of that object the threat cannot see, so a fence behind him
	// still counts. Soft cover stays on the threat side.
	protected bool PickContactCover(
		IEntity body,
		out vector spot,
		out vector wallDir,
		out int coverKind,
		int minKind,
		float reachOverride,
		bool towardPoint,
		float minFromSelf,
		bool singlePassFresh = false)
	{
		spot = body.GetOrigin();
		wallDir = vector.Zero;
		coverKind = 0;
		vector threat;
		bool known = CoverThreat(body, threat);
		float nearReach = CoverRadius();
		float reach = nearReach;
		if (singlePassFresh)
			reach = Math.Max(nearReach * 1.6, 40);
		if (reachOverride > reach)
			reach = reachOverride;
		vector point = vector.Zero;
		bool hasPoint = m_AttackWaypoint != null;
		if (hasPoint)
			point = m_AttackWaypoint.GetOrigin();
		bool steer = towardPoint && hasPoint;
		bool towardOnly = singlePassFresh && SeekCoverTowardPoint();

		float best = -1;
		int bestKind = 0;
		int bestTier = -100;
		bool found = false;
		bool bestIsPost = false;
		int bestPost = -1;
		BaseBuilding bestBuilding;
		m_bCoverPost = false;
		vector bestDir;
		vector origin = body.GetOrigin();
		float here = 0;
		if (hasPoint)
			here = FlatDistance(origin, point);
		vector toThreat = vector.Zero;
		float threatDist = 0;
		bool aimed = false;
		if (known)
		{
			toThreat = threat - origin;
			toThreat[1] = 0;
			threatDist = toThreat.Length();
			if (threatDist > 0.5)
			{
				toThreat = toThreat / threatDist;
				aimed = true;
			}
		}

		for (int step = 0; step < 16; step++)
		{
			float angle = (Math.PI2 * step) / 16;
			vector dir = Vector(Math.Sin(angle), 0, Math.Cos(angle));
			float toward = 1;
			if (aimed)
				toward = vector.Dot(dir, toThreat);

			float distance;
			int kind = ProbeCoverKind(origin, dir, reach, distance);
			if (kind <= 0)
				continue;

			if (singlePassFresh && kind < 2 && distance > nearReach)
				continue;

			// Road and ground only count toward the threat. A fence or
			// building counts from any side. A solid spot still wins
			// by rank when one was actually accepted.
			if (aimed && kind < 2 && toward < 0.35)
				continue;

			vector candidate;
			vector face = dir;
			bool rayPost = false;
			int rayPostIndex = -1;
			BaseBuilding rayBuilding;
			if (aimed && kind >= 3)
			{
				BaseBuilding building = CoverBuilding(m_CoverTrace.TraceEnt);
				vector postSpot;
				vector postFace;
				int postIndex;
				if (building)
				{
					bool inside = KK_GarrisonHold.PositionInside(building, origin);
					if ((inside || distance <= 12) && FindCoverPost(building, origin, threat, inside, postSpot, postFace, postIndex))
					{
						candidate = postSpot;
						face = postFace;
						rayPost = true;
						rayPostIndex = postIndex;
						rayBuilding = building;
					}
					else
					{
						// No safe/nearby interior post; still allow exterior wall/corner cover.
						kind = 2;
					}
				}
			}
			if (!rayPost && aimed && kind >= 2)
			{
				vector hit = origin + (dir * distance);
				hit[1] = origin[1];
				if (!LeeSpot(origin, hit, threat, candidate))
					continue;

				vector candToThreat = threat - candidate;
				candToThreat[1] = 0;
				if (candToThreat.Length() > 0.5)
				{
					candToThreat.Normalize();
					face = candToThreat;
				}
				else
				{
					face = toThreat;
				}
			}
			else if (!rayPost)
			{
				candidate = CoverSpot(origin, dir, distance);
				if (distance < 1.6 && kind >= 2)
					candidate = OnNavmesh(origin);

				if (aimed)
				{
					vector candToThreat = threat - candidate;
					candToThreat[1] = 0;
					if (candToThreat.Length() <= 0.5)
						continue;

					candToThreat.Normalize();
					if (!CoverShields(candidate, candToThreat))
						continue;

					face = candToThreat;
				}
			}

			if (SkipsCover(candidate))
				continue;

			float run = FlatDistance(origin, candidate);
			if (minFromSelf > 0 && run < minFromSelf)
				continue;

			float moveToward = 0;
			float candThreatDist = threatDist;
			if (aimed)
			{
				if (run > 0.5)
				{
					vector moveDelta = candidate - origin;
					moveDelta[1] = 0;
					moveToward = vector.Dot(moveDelta / run, toThreat);
				}

				candThreatDist = FlatDistance(candidate, threat);
				// Never run past a threat or into close-quarters with it just to reach cover.
				if (moveToward > 0.5 && run > 2.0)
				{
					if (candThreatDist < CloseRange() || run >= threatDist * 0.85)
						continue;
				}
			}

			if (CoverCrowded(body, candidate) && kind <= bestKind)
				continue;

			if (kind < minKind)
				continue;

			bool onRoad = SpotIsOnRoad(candidate);
			if (kind < 2 && onRoad)
				continue;

			bool isToward = !hasPoint || FlatDistance(candidate, point) <= here + 2;
			if ((steer || towardOnly) && !isToward)
				continue;

			int tier = 0;
			if (singlePassFresh)
			{
				if (kind >= 2)
				{
					if (distance <= nearReach)
						tier = 4;
					else
						tier = 2;
				}
				if (onRoad)
					tier -= 2;
				if (isToward && (!aimed || threatDist >= 60))
					tier++;
			}
			else if (!onRoad)
			{
				tier = 1;
			}

			// Prefer lateral or rear cover over dashing straight toward a nearby threat.
			if (aimed && moveToward > 0.45 && run > 4.0 && candThreatDist < threatDist - 2.0)
			{
				if (threatDist < 30)
					tier -= 2;
				else if (threatDist < 60)
					tier -= 1;
			}

			if (tier < bestTier)
				continue;

			// Solid cover (kind >= 2) always beats soft cover (kind < 2) in the same tier.
			// Between exterior solid (kind == 2) and interior post (kind == 3), compare by
			// effective distance (4m bonus for interior) so a distant building doesn't beat
			// a solid wall right next to the soldier.
			float effectiveRun = run;
			if (kind >= 3)
				effectiveRun = Math.Max(run - 4.0, 0);

			if (tier == bestTier)
			{
				bool candSolid = kind >= 2;
				bool bestSolid = bestKind >= 2;
				if (candSolid != bestSolid)
				{
					if (!candSolid)
						continue;
				}
				else if (best >= 0 && effectiveRun >= best)
				{
					continue;
				}
			}

			bestTier = tier;
			bestKind = kind;
			best = effectiveRun;
			bestDir = face;
			spot = candidate;
			found = true;
			bestIsPost = rayPost;
			bestPost = rayPostIndex;
			bestBuilding = rayBuilding;
		}

		if (found)
		{
			wallDir = bestDir;
			coverKind = bestKind;
			m_bCoverPost = bestIsPost;
			if (bestIsPost)
			{
				m_CoverPostBuilding = bestBuilding;
				m_iCoverPost = bestPost;
			}
		}

		return found;
	}

	// A new bullet hit since the last cover change. The hit is consumed
	// here, and another one inside the cooldown does not search again.
	protected bool FreshLandedShot(AIAgent agent, IEntity body)
	{
		float when;
		if (!agent || !KK_GarrisonHold.LandedShotWhen(body, when))
			return false;

		if (m_mShotCoverAt.Contains(agent) && m_mShotCoverAt.Get(agent) >= when)
			return false;

		m_mShotCoverAt.Set(agent, when);

		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();

		if (m_mShotSearchAt.Contains(agent) && now - m_mShotSearchAt.Get(agent) < COVER_SHOT_COOLDOWN_MS)
			return false;

		m_mShotSearchAt.Set(agent, now);
		return true;
	}

	// Still running to this cover. Keep it when the spot shields him
	// from the threat and the path ahead does not go straight at him.
	protected bool CoverRunWorthFinishing(IEntity body, vector spot)
	{
		vector threat;
		if (!CoverThreat(body, threat))
			return true;

		vector toCoverThreat = threat - spot;
		toCoverThreat[1] = 0;
		if (toCoverThreat.Length() <= 0.5)
			return false;

		toCoverThreat.Normalize();
		if (!CoverShields(spot, toCoverThreat))
			return false;

		vector routeDir;
		if (!KK_GarrisonHold.CoverSprintPathDir(body, spot, routeDir))
			return true;

		vector toThreat = threat - body.GetOrigin();
		toThreat[1] = 0;
		float threatDist = toThreat.Length();
		if (threatDist <= 0.5 || threatDist > COVER_DETOUR_ABORT_RANGE)
			return true;

		routeDir.Normalize();
		toThreat.Normalize();
		return vector.Dot(routeDir, toThreat) < COVER_DETOUR_ABORT_DOT;
	}

	// Solid cover (wall, fence, building) holds until the visible threat is
	// dealt with, unless fire comes from the unshielded side. Weak/open cover
	// still upgrades quickly.
	protected bool CoverLeaveDue(AIAgent agent, IEntity body, float now, int kind)
	{
		bool exposed = FlybyFromExposedSide(agent, body);
		if (kind >= 2 && !exposed)
		{
			if (SeesCurrentTarget(agent))
				return false;

			return CoverRotateDue(agent, now);
		}

		if (!agent || !m_mCoverHold.Contains(agent))
			return false;

		float seconds = 4;
		if (exposed)
			seconds = 1.5;

		return now - m_mCoverHold.Get(agent) >= seconds * 1000 * CoverStagger(agent);
	}

	// The post faces out the opening. A flyby whose muzzle sits in that arc
	// is the side the wall does not block. No facing means the shot counts.
	protected bool FlybyFromExposedSide(AIAgent agent, IEntity body)
	{
		vector from;
		if (!KK_GarrisonHold.ShotFrom(body, from))
			return false;

		if (!agent || !m_mContactWall.Contains(agent))
			return true;

		vector wall = m_mContactWall.Get(agent);
		wall[1] = 0;
		if (wall.Length() < 0.01)
			return true;

		wall.Normalize();
		return vector.Dot(wall, from) > 0.5;
	}

	// Another man's contact cover is already this close. His own spot does not count.
	protected bool CoverCrowded(IEntity body, vector candidate)
	{
		if (!ContactManeuverOn() || !m_AttackWaypoint)
			return false;

		float spread = m_AttackWaypoint.GetContactSpread();
		if (spread <= 0)
			return false;

		AIAgent self = null;
		AIControlComponent control = AIControlComponent.Cast(
			body.FindComponent(AIControlComponent)
		);
		if (control)
			self = control.GetAIAgent();

		for (int i = 0; i < m_mContactCover.Count(); i++)
		{
			AIAgent other = m_mContactCover.GetKey(i);
			if (!other || other == self)
				continue;

			if (FlatDistance(candidate, m_mContactCover.GetElement(i)) < spread)
				return true;
		}

		return false;
	}

	protected bool SeekCoverTowardPoint()
	{
		return m_AttackWaypoint && m_AttackWaypoint.GetCoverSeek() == KK_ECoverSeek.DESTINATION;
	}

	protected float CoverStagger(AIAgent agent)
	{
		int index = 0;
		int seen = 0;
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent other : pair.m_aAgents)
			{
				if (other == agent)
					index = seen;

				seen++;
			}
		}

		return 1 + (Math.Mod(index, 4) * 0.25);
	}

	// 3 building, 2 other tall object, 1 terrain or road, 0 not cover.
	// Foliage is stepped through. A low road edge is not cover.
	protected int ProbeCoverKind(vector feet, vector direction, float reach, out float distance)
	{
		distance = -1;
		direction[1] = 0;
		if (direction.Length() < 0.01 || reach <= 0)
			return 0;

		direction.Normalize();
		float travelled = 0;
		vector start = feet + Vector(0, 1.15, 0) + (direction * 0.35);
		IEntity hitEnt;
		bool road = false;
		bool saw = false;

		for (int hop = 0; hop < 4; hop++)
		{
			float remaining = reach - travelled;
			if (remaining < 0.6)
				return 0;

			float segment = RayCoverSegment(start, direction, remaining, hitEnt);
			if (segment < 0)
				return 0;

			string material = m_CoverTrace.TraceMaterial;
			if (CoverNameIsFoliage(hitEnt, material))
			{
				float skip = segment + 0.4;
				travelled += skip;
				start = start + (direction * skip);
				continue;
			}

			distance = travelled + segment;
			road = CoverNameIsRoad(hitEnt, material);
			saw = true;
			break;
		}

		if (!saw)
			return 0;

		IEntity lowEnt = hitEnt;
		if (CoverEntityIsBuilding(lowEnt))
			return 3;

		IEntity highEnt;
		float high = RayCoverSegment(
			feet + Vector(0, 1.75, 0) + (direction * 0.35),
			direction,
			reach,
			highEnt
		);
		bool tall = high >= 0 && Math.AbsFloat(high - distance) < 1.4;
		if (!tall)
		{
			if (road || !lowEnt)
				return 0;

			// Chest high and solid. A fence or low wall. He crouches here.
			return 2;
		}

		if (road)
			return 0;

		if (!lowEnt)
			return 1;

		return 2;
	}

	protected BaseBuilding CoverBuilding(IEntity entity)
	{
		IEntity cursor = entity;
		while (cursor)
		{
			BaseBuilding building = BaseBuilding.Cast(cursor);
			if (building)
				return building;

			cursor = cursor.GetParent();
		}

		return null;
	}

	protected KK_BuildingInteriorPlan CoverPlan(BaseBuilding building)
	{
		if (!building || !m_Group || !m_Pathfinding)
			return null;

		if (m_FailedCoverPlans.Contains(building))
			return null;

		if (m_mCoverPlans.Contains(building))
			return m_mCoverPlans.Get(building);

		KK_BuildingInteriorPlan plan = new KK_BuildingInteriorPlan();
		float horizontal = 2.5;
		float vertical = 1.5;
		float deduplicate = 1.25;
		float cluster = 4;
		bool filterSurfaces = true;
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (mode)
		{
			horizontal = mode.KK_GetHorizontalSpacing();
			vertical = mode.KK_GetVerticalSpacing();
			deduplicate = mode.KK_GetDeduplicateDistance();
			cluster = mode.KK_GetClusterRadius();
			filterSurfaces = mode.KK_GetFilterBuildingSurfaces();
		}

		bool ready = plan.Generate(
			m_Group,
			m_Pathfinding,
			building,
			horizontal,
			vertical,
			deduplicate,
			cluster,
			false,
			filterSurfaces,
			true
		);
		if (!ready)
		{
			m_FailedCoverPlans.Insert(building);
			return null;
		}

		m_mCoverPlans.Set(building, plan);
		return plan;
	}

	protected bool PlanUsesAuthoredPosts(notnull KK_BuildingInteriorPlan plan)
	{
		array<ref KK_InteriorTarget> targets = plan.GetTargets();
		if (!targets)
			return false;

		foreach (KK_InteriorTarget target : targets)
		{
			if (!target || target.m_iAuthoredId < 0)
				continue;

			if (target.m_eOpening == KK_EInteriorOpening.WINDOW || target.m_eOpening == KK_EInteriorOpening.DOOR)
				return true;
		}

		return false;
	}

	protected bool FindCoverPost(
		BaseBuilding building,
		vector origin,
		vector threat,
		bool inside,
		out vector spot,
		out vector face,
		out int postIndex)
	{
		spot = origin;
		face = vector.Zero;
		postIndex = -1;
		KK_BuildingInteriorPlan plan = CoverPlan(building);
		if (!plan)
			return false;

		array<ref KK_InteriorTarget> targets = plan.GetTargets();
		if (!targets)
			return false;

		// From outside, don't enter a building if its exterior doors are far away
		// or force running toward the threat to get inside.
		if (!inside && !HasSafeEntryDoor(building, targets, origin, threat))
			return false;

		bool authored = PlanUsesAuthoredPosts(plan);
		bool found = false;
		float best = 0;

		for (int i = 0; i < targets.Count(); i++)
		{
			KK_InteriorTarget target = targets[i];
			if (!target)
				continue;

			// Outside: same floor only. Inside: within 2 floors up or down.
			float dy = target.m_vPosition[1] - origin[1];
			if (inside)
			{
				if (Math.AbsFloat(dy) > 7.0)
					continue;
			}
			else if (Math.AbsFloat(dy) > 2.2)
			{
				continue;
			}

			if (PostHeld(building, i))
				continue;

			if (SkipsCover(target.m_vPosition))
				continue;

			bool authoredPost = target.m_iAuthoredId >= 0 &&
				(target.m_eOpening == KK_EInteriorOpening.WINDOW || target.m_eOpening == KK_EInteriorOpening.DOOR);
			if (authored && !authoredPost)
				continue;

			if (!authored)
			{
				if (target.m_eOpening == KK_EInteriorOpening.DOOR)
				{
					if (!DoorLeavesBuilding(target.m_vPosition, target.m_vFacing, building))
						continue;
				}
				else if (target.m_eOpening != KK_EInteriorOpening.WINDOW)
				{
					continue;
				}
			}

			vector facing = target.m_vFacing;
			facing[1] = 0;
			if (facing.Length() < 0.01)
				continue;

			facing.Normalize();
			vector toThreat = threat - target.m_vPosition;
			toThreat[1] = 0;
			if (toThreat.Length() < 0.5)
				continue;

			toThreat.Normalize();
			if (vector.Dot(facing, toThreat) <= 0.7)
				continue;

			float run = FlatDistance(origin, target.m_vPosition);
			if (found && run >= best)
				continue;

			best = run;
			spot = target.m_vPosition;
			face = facing;
			postIndex = i;
			found = true;
		}

		return found;
	}

	// Checks whether the building has an exterior door near the soldier that
	// does not require running toward the threat to enter. If the plan has no
	// exterior doors recorded (e.g. open shed or authored-window-only), allow it.
	protected bool HasSafeEntryDoor(
		BaseBuilding building,
		notnull array<ref KK_InteriorTarget> targets,
		vector origin,
		vector threat)
	{
		vector toThreat = threat - origin;
		toThreat[1] = 0;
		bool hasThreat = toThreat.Length() > 0.5;
		if (hasThreat)
			toThreat.Normalize();

		bool anyExteriorDoor = false;
		foreach (KK_InteriorTarget target : targets)
		{
			if (!target || target.m_eOpening != KK_EInteriorOpening.DOOR)
				continue;

			if (Math.AbsFloat(target.m_vPosition[1] - origin[1]) > 2.2)
				continue;

			if (target.m_iAuthoredId < 0 && !DoorLeavesBuilding(target.m_vPosition, target.m_vFacing, building))
				continue;

			anyExteriorDoor = true;
			float doorDist = FlatDistance(origin, target.m_vPosition);
			if (doorDist > 10)
				continue;

			if (doorDist <= 3.5 || !hasThreat)
				return true;

			vector toDoor = target.m_vPosition - origin;
			toDoor[1] = 0;
			if (toDoor.Length() <= 0.1)
				return true;

			toDoor.Normalize();
			if (vector.Dot(toDoor, toThreat) <= 0.35)
				return true;
		}

		return !anyExteriorDoor;
	}

	protected bool PostHeld(BaseBuilding building, int postIndex)
	{
		array<AIAgent> gone = {};
		bool held = false;
		foreach (AIAgent agent, int index : m_mPostIndex)
		{
			if (!CanFight(agent))
			{
				gone.Insert(agent);
				continue;
			}

			if (index != postIndex)
				continue;

			if (m_mPostBuilding.Contains(agent) && m_mPostBuilding.Get(agent) == building)
				held = true;
		}

		foreach (AIAgent agent : gone)
			ReleaseCoverPost(agent);

		return held;
	}

	protected bool DoorLeavesBuilding(vector position, vector facing, BaseBuilding building)
	{
		facing[1] = 0;
		if (facing.Length() < 0.01)
			return false;

		facing.Normalize();
		IEntity hit;
		float distance = RayCoverSegment(position + Vector(0, 1.2, 0) + (facing * 0.4), facing, 6, hit);
		if (distance < 0)
			return true;

		return CoverBuilding(hit) != building;
	}

	protected void BindCoverPost(AIAgent agent)
	{
		ReleaseCoverPost(agent);
		if (!agent || !m_bCoverPost || !m_CoverPostBuilding)
			return;

		ReserveCoverPost(agent, m_CoverPostBuilding, m_iCoverPost);
	}

	protected void ReserveCoverPost(AIAgent agent, BaseBuilding building, int postIndex)
	{
		if (!agent || !building || postIndex < 0)
			return;

		m_mPostBuilding.Set(agent, building);
		m_mPostIndex.Set(agent, postIndex);
	}

	protected void ReleaseCoverPost(AIAgent agent)
	{
		if (!agent)
			return;

		m_mPostBuilding.Remove(agent);
		m_mPostIndex.Remove(agent);
	}

	// A point just past the face, away from the threat. A snap back onto
	// the face the threat can see is rejected. A step to either side
	// catches the corner when the straight point falls inside the building.
	protected bool LeeSpot(vector origin, vector hit, vector threat, out vector spot)
	{
		spot = origin;
		vector hitToThreat = threat - hit;
		hitToThreat[1] = 0;
		if (hitToThreat.Length() <= 0.5)
			return false;

		hitToThreat.Normalize();
		vector side = Vector(-hitToThreat[2], 0, hitToThreat[0]);
		bool found = false;
		float best = 0;

		for (int i = 0; i < 6; i++)
		{
			float back = 1.35;
			float slide = 0;
			if (i == 1 || i == 4 || i == 5)
				back = 3.2;
			if (i == 2 || i == 4)
				slide = 2.5;
			if (i == 3 || i == 5)
				slide = -2.5;

			vector raw = hit - (hitToThreat * back) + (side * slide);
			raw[1] = origin[1];
			vector candidate;
			if (!m_Pathfinding || !m_Pathfinding.GetClosestPositionOnNavmesh(raw, Vector(2, 2, 2), candidate))
				continue;
			vector fromHit = candidate - hit;
			fromHit[1] = 0;
			if (vector.Dot(fromHit, hitToThreat) > 0.4)
				continue;

			vector candToThreat = threat - candidate;
			candToThreat[1] = 0;
			if (candToThreat.Length() <= 0.5)
				continue;

			candToThreat.Normalize();
			if (!CoverShields(candidate, candToThreat))
				continue;

			float run = FlatDistance(origin, candidate);
			if (found && run >= best)
				continue;

			best = run;
			spot = candidate;
			found = true;
		}

		return found;
	}

	// The candidate is in the lee. A short ray toward the threat has to
	// meet the cover, and at least one shoulder ray has to meet it at a
	// similar distance so a wall running parallel to the threat is rejected.
	protected bool CoverShields(vector spot, vector toThreat)
	{
		float center = CoverShieldRay(spot, toThreat);
		if (center < 0)
			return false;

		vector side = Vector(-toThreat[2], 0, toThreat[0]);
		float left = CoverShieldRay(spot - (side * 0.35), toThreat);
		if (left >= 0 && Math.AbsFloat(left - center) <= 0.45)
			return true;

		float right = CoverShieldRay(spot + (side * 0.35), toThreat);
		if (right >= 0 && Math.AbsFloat(right - center) <= 0.45)
			return true;

		return false;
	}

	protected float CoverShieldRay(vector spot, vector toThreat)
	{
		IEntity hit;
		// A short step forward, so a start buried in the wall is not a hit.
		// Long enough to reach a spot 3.2 m back from the face.
		vector start = spot + Vector(0, 1.1, 0) + (toThreat * 0.2);
		float distance = RayCoverSegment(start, toThreat, 3.5, hit);
		if (distance < 0.15)
			return -1;

		string material = m_CoverTrace.TraceMaterial;
		if (CoverNameIsFoliage(hit, material) || CoverNameIsRoad(hit, material))
			return -1;

		return distance;
	}

	// True when a solid obstacle (fence, wall, barrier) sits between the soldier
	// and his cover spot, so he stays on MoveIndividually to vault or route
	// around it instead of snapping onto the spot from the wrong side.
	protected bool ObstacleBetweenCover(IEntity body, vector spot)
	{
		if (!body)
			return false;

		vector origin = body.GetOrigin();
		vector delta = spot - origin;
		delta[1] = 0;
		float dist = delta.Length();
		if (dist <= 0.35)
			return false;

		delta.Normalize();
		float reach = dist - 0.4;
		if (reach <= 0.15)
			return false;

		IEntity hit;
		float hitDist = RayCoverSegment(origin + Vector(0, 0.65, 0) + (delta * 0.25), delta, reach, hit);
		if (hitDist < 0)
			return false;

		string material = m_CoverTrace.TraceMaterial;
		if (CoverNameIsFoliage(hit, material) || CoverNameIsRoad(hit, material))
			return false;

		return true;
	}

	protected float RayCoverSegment(vector start, vector direction, float reach, out IEntity hitEnt)
	{
		hitEnt = null;
		BaseWorld world;
		if (GetGame())
			world = GetGame().GetWorld();

		if (!world || reach <= 0)
			return -1;

		if (!m_CoverTrace)
			m_CoverTrace = new TraceParam();

		m_CoverTrace.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		m_CoverTrace.Start = start;
		m_CoverTrace.End = start + (direction * reach);
		m_CoverTrace.Exclude = null;
		m_CoverTrace.TraceEnt = null;

		float fraction = world.TraceMove(m_CoverTrace, FilterCover);
		hitEnt = m_CoverTrace.TraceEnt;
		if (fraction >= 0.98)
			return -1;

		return fraction * reach;
	}

	protected bool CoverEntityIsBuilding(IEntity entity)
	{
		IEntity cursor = entity;
		while (cursor)
		{
			if (BaseBuilding.Cast(cursor))
				return true;

			if (CoverTextIsBuilding(cursor.GetName()) || CoverTextIsBuilding(cursor.ClassName()))
				return true;

			EntityPrefabData prefabData = cursor.GetPrefabData();
			if (prefabData && CoverTextIsBuilding(string.Format("%1", prefabData.GetPrefabName())))
				return true;

			cursor = cursor.GetParent();
		}

		return false;
	}

	protected bool CoverTextIsBuilding(string name)
	{
		if (name.IsEmpty())
			return false;

		string lower = name;
		lower.ToLower();
		return lower.Contains("building") ||
			lower.Contains("house") ||
			lower.Contains("structur") ||
			lower.Contains("wall") ||
			lower.Contains("bunker") ||
			lower.Contains("ruin") ||
			lower.Contains("barrack");
	}

	protected bool CoverNameIsRoad(IEntity entity, string material)
	{
		if (CoverTextIsRoad(material))
			return true;

		IEntity cursor = entity;
		while (cursor)
		{
			if (CoverTextIsRoad(cursor.GetName()) || CoverTextIsRoad(cursor.ClassName()))
				return true;

			EntityPrefabData prefabData = cursor.GetPrefabData();
			if (prefabData && CoverTextIsRoad(string.Format("%1", prefabData.GetPrefabName())))
				return true;

			cursor = cursor.GetParent();
		}

		return false;
	}

	protected bool SpotIsOnRoad(vector spot)
	{
		BaseWorld world;
		if (GetGame())
			world = GetGame().GetWorld();

		if (!world)
			return false;

		if (!m_CoverTrace)
			m_CoverTrace = new TraceParam();

		m_CoverTrace.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		m_CoverTrace.Start = spot + Vector(0, 0.8, 0);
		m_CoverTrace.End = spot - Vector(0, 1.2, 0);
		m_CoverTrace.Exclude = null;
		m_CoverTrace.TraceEnt = null;

		float fraction = world.TraceMove(m_CoverTrace, FilterCover);
		if (fraction >= 0.99)
			return false;

		return CoverNameIsRoad(m_CoverTrace.TraceEnt, m_CoverTrace.TraceMaterial);
	}

	protected bool CoverTextIsRoad(string name)
	{
		if (name.IsEmpty())
			return false;

		string lower = name;
		lower.ToLower();
		return lower.Contains("road") ||
			lower.Contains("asphalt") ||
			lower.Contains("tarmac") ||
			lower.Contains("cobble") ||
			lower.Contains("street") ||
			lower.Contains("highway") ||
			lower.Contains("sidewalk") ||
			lower.Contains("pavement") ||
			lower.Contains("curb") ||
			lower.Contains("kerb");
	}

	protected bool CoverNameIsFoliage(IEntity entity, string material)
	{
		if (CoverTextIsFoliage(material))
			return true;

		if (!entity)
			return false;

		if (CoverTextIsFoliage(entity.GetName()) || CoverTextIsFoliage(entity.ClassName()))
			return true;

		EntityPrefabData prefabData = entity.GetPrefabData();
		if (!prefabData)
			return false;

		return CoverTextIsFoliage(string.Format("%1", prefabData.GetPrefabName()));
	}

	protected bool CoverTextIsFoliage(string name)
	{
		if (name.IsEmpty())
			return false;

		string lower = name;
		lower.ToLower();
		return lower.Contains("grass") ||
			lower.Contains("bush") ||
			lower.Contains("foliage") ||
			lower.Contains("shrub") ||
			lower.Contains("hedge") ||
			lower.Contains("tree");
	}

	// Short of the surface, on the side he is already on. A navmesh snap
	// through the wall is discarded, or he sprints at a point he cannot reach.
	protected vector CoverSpot(vector origin, vector dir, float hit)
	{
		float back = hit - 1.35;
		if (back < 0.45)
			back = 0.45;

		vector candidate = OnNavmesh(origin + (dir * back));
		vector to = candidate - origin;
		to[1] = 0;
		float along = vector.Dot(to, dir);
		if (along >= 0.3 && along <= hit - 0.35)
			return candidate;

		candidate = origin + (dir * back);
		candidate[1] = origin[1];
		return candidate;
	}

	// When a soldier is on a road and no solid cover was found, get him off
	// the road onto nearby off-road navmesh (preferring lateral/ditch spots).
	protected bool PickOffRoadSpot(
		IEntity body,
		out vector spot,
		out vector wallDir,
		out int coverKind,
		float minFromSelf)
	{
		spot = body.GetOrigin();
		wallDir = vector.Zero;
		coverKind = 0;
		if (!m_Pathfinding)
			return false;

		vector origin = body.GetOrigin();
		if (!SpotIsOnRoad(origin))
			return false;

		vector threat;
		bool known = CoverThreat(body, threat);
		vector toThreat = vector.Zero;
		bool aimed = false;
		if (known)
		{
			toThreat = threat - origin;
			toThreat[1] = 0;
			if (toThreat.Length() > 0.5)
			{
				toThreat.Normalize();
				aimed = true;
			}
		}

		float maxReach = Math.Max(CoverRadius(), 22);
		float steps[5] = { 4, 7, 11, 16, 22 };
		bool found = false;
		float bestScore = 999999;
		vector bestDir = vector.Zero;

		for (int i = 0; i < 16; i++)
		{
			float angle = (Math.PI2 * i) / 16;
			vector dir = Vector(Math.Sin(angle), 0, Math.Cos(angle));
			float toward = 0;
			if (aimed)
				toward = vector.Dot(dir, toThreat);

			for (int s = 0; s < 5; s++)
			{
				float dist = steps[s];
				if (dist > maxReach)
					break;

				vector raw = origin + (dir * dist);
				raw[1] = origin[1];
				vector candidate;
				if (!m_Pathfinding.GetClosestPositionOnNavmesh(raw, Vector(2, 2, 2), candidate))
					continue;

				if (SpotIsOnRoad(candidate))
					continue;

				// Step a little further off the verge if navmesh allows.
				vector deeperRaw = candidate + (dir * 2.5);
				deeperRaw[1] = candidate[1];
				vector deeper;
				if (m_Pathfinding.GetClosestPositionOnNavmesh(deeperRaw, Vector(2, 2, 2), deeper) && !SpotIsOnRoad(deeper))
					candidate = deeper;

				if (SkipsCover(candidate))
					continue;

				float run = FlatDistance(origin, candidate);
				if (minFromSelf > 0 && run < minFromSelf)
					continue;

				if (CoverCrowded(body, candidate))
					continue;

				// Prefer short sprints, lateral movement off the road, and lower ground (ditches).
				float score = run;
				if (aimed && toward > 0.6)
					score += 6;
				if (candidate[1] < origin[1] - 0.35)
					score -= 3;

				if (!found || score < bestScore)
				{
					found = true;
					bestScore = score;
					spot = candidate;
					bestDir = dir;
				}
				break;
			}
		}

		if (!found)
			return false;

		if (aimed)
			wallDir = toThreat;
		else
			wallDir = bestDir;
		coverKind = 1;
		return true;
	}

	// A new contact looks for solid cover first, expanding outward before
	// ever falling back to off-road terrain cover. The cover he just left is
	// refused, so losing sight does not walk him back into it.
	protected bool PickFreshCover(
		AIAgent agent,
		IEntity body,
		out vector spot,
		out vector wall,
		out int kind,
		float minFromSelf)
	{
		NoteLeftCover(agent);
		bool found = PickContactCover(body, spot, wall, kind, 0, 0, false, minFromSelf, true);
		if (!found && minFromSelf > 0)
			found = PickContactCover(body, spot, wall, kind, 0, 0, false, 0, true);
		if (!found)
			found = PickOffRoadSpot(body, spot, wall, kind, minFromSelf);
		if (!found && minFromSelf > 0)
			found = PickOffRoadSpot(body, spot, wall, kind, 0);
		m_bLeftCover = false;
		return found;
	}

	protected void RememberLeftCover(AIAgent agent)
	{
		if (!agent || !m_mContactCover.Contains(agent))
			return;

		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();
		vector left = m_mContactCover.Get(agent);
		bool duplicate = m_mLeftCover.Contains(agent) &&
			m_mLeftCoverAt.Contains(agent) &&
			now - m_mLeftCoverAt.Get(agent) < LEFT_COVER_MS &&
			vector.DistanceSq(m_mLeftCover.Get(agent), left) < 0.01;
		m_mLeftCover.Set(agent, left);
		m_mLeftCoverAt.Set(agent, now);

		if (!duplicate && SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat("KK: Attack %1 left cover at %2", SoldierName(agent), left);
	}

	protected void NoteLeftCover(AIAgent agent)
	{
		m_bLeftCover = false;
		if (!agent || !m_mLeftCover.Contains(agent))
			return;

		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();
		float since = 0;
		if (m_mLeftCoverAt.Contains(agent))
			since = m_mLeftCoverAt.Get(agent);
		if (now - since > LEFT_COVER_MS)
		{
			m_mLeftCover.Remove(agent);
			m_mLeftCoverAt.Remove(agent);
			return;
		}

		m_bLeftCover = true;
		m_vLeftCover = m_mLeftCover.Get(agent);
	}

	// The cover he just left. A rotate will not pick it again, and neither
	// will the next contact while that spot is still remembered.
	protected bool SkipsCover(vector candidate)
	{
		float gap = 6;
		if (m_AttackWaypoint)
			gap = m_AttackWaypoint.GetCoverRotateGap();

		if (m_bSkipCover && FlatDistance(candidate, m_vSkipCover) < gap)
			return true;

		return m_bLeftCover && FlatDistance(candidate, m_vLeftCover) < gap;
	}

	// Planted long enough. A target, or a shot he can still take, does not
	// hold him. Later men wait a little longer so the squad does not step off together.
	protected bool CoverRotateDue(AIAgent agent, float now)
	{
		if (!agent || !m_AttackWaypoint)
			return false;

		float seconds = m_AttackWaypoint.GetCoverRotate();
		if (seconds <= 0 || !m_mCoverHold.Contains(agent))
			return false;

		float wait = seconds * 1000 * CoverStagger(agent);
		return now - m_mCoverHold.Get(agent) >= wait;
	}

	protected bool CoverThreat(IEntity body, out vector threat)
	{
		if (ContactThreat(body, threat))
			return true;

		if (SquadThreat(threat))
			return true;

		vector shotDir;
		if (body && KK_GarrisonHold.ShotFrom(body, shotDir))
		{
			shotDir[1] = 0;
			if (shotDir.Length() > 0.01)
			{
				shotDir.Normalize();
				threat = body.GetOrigin() + (shotDir * 50);
				return true;
			}
		}

		threat = vector.Zero;
		return false;
	}

	protected bool ContactThreat(IEntity body, out vector threat)
	{
		threat = vector.Zero;
		if (!body)
			return false;

		AIControlComponent control = AIControlComponent.Cast(
			body.FindComponent(AIControlComponent)
		);
		if (!control)
			return false;

		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(control.GetAIAgent());
		if (!soldier || !soldier.m_UtilityComponent || !soldier.m_UtilityComponent.m_CombatComponent)
			return false;

		BaseTarget target = soldier.m_UtilityComponent.m_CombatComponent.GetCurrentTarget();
		if (!KK_GarrisonHold.IsLivingTarget(target))
			return false;

		IEntity enemy = target.GetTargetEntity();
		if (enemy)
			threat = enemy.GetOrigin();
		else
			threat = target.GetLastSeenPosition();

		return threat != vector.Zero;
	}

	protected float RayCoverDistance(vector feet, vector direction, float reach)
	{
		BaseWorld world;
		if (GetGame())
			world = GetGame().GetWorld();

		if (!world || reach <= 0)
			return -1;

		direction[1] = 0;
		if (direction.Length() < 0.01)
			return -1;

		direction.Normalize();
		vector start = feet + Vector(0, 1.2, 0) + (direction * 0.35);

		if (!m_CoverTrace)
			m_CoverTrace = new TraceParam();

		m_CoverTrace.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		m_CoverTrace.Start = start;
		m_CoverTrace.End = start + (direction * reach);
		m_CoverTrace.Exclude = null;
		m_CoverTrace.TraceEnt = null;

		float fraction = world.TraceMove(m_CoverTrace, FilterCover);
		if (fraction >= 0.98)
			return -1;

		return fraction * reach;
	}

	// Attack engage has locked his feet for a plant. The advance step,
	// bound, and take cover clocks must wait that out.
	protected bool EngagePlantHolds(AIAgent agent)
	{
		return agent && KK_GarrisonHold.IsEngageStopped(agent);
	}

	protected bool PairEngagePlant(notnull KK_AttackPair pair)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (EngagePlantHolds(agent))
				return true;
		}

		return false;
	}

	// Push a "since" stamp forward so the wait does not elapse while
	// engage has his feet.
	protected void SlideAgentClock(map<AIAgent, float> clocks, AIAgent agent)
	{
		if (!clocks || !agent || m_fEvalDt <= 0 || !clocks.Contains(agent))
			return;

		clocks.Set(agent, clocks.Get(agent) + m_fEvalDt);
	}

	// Hurt, able to heal, and in a fight. Safe cover first, unless a close
	// enemy still has to be dealt with. The heal itself waits until he
	// is on cover the threat cannot see. A fresh hit keeps him on the fight.
	protected bool HoldHealOrCover(AIAgent agent, KK_AttackMover mover, float now)
	{
		if (ServingTreatment(agent))
			return HoldTreatment(agent, mover, now);

		if (HoldSelfHeal(agent, mover, now))
			return true;

		return SeekHealCover(agent, now);
	}

	protected bool SeekHealCover(AIAgent agent, float now)
	{
		if (!agent || !agent.GetControlledEntity())
			return false;

		if (KK_GarrisonHold.HealStarted(agent) || KK_GarrisonHold.HealGesturePlaying(agent))
			return true;

		if (!KK_GarrisonHold.CanSelfHeal(agent))
		{
			ClearHealCover(agent);
			return false;
		}

		if (!KK_GarrisonHold.HealAfterHitReady(agent))
		{
			ClearHealCover(agent);
			return false;
		}

		IEntity body = agent.GetControlledEntity();
		IEntity closeEnemy;
		vector closeAim;
		if (KK_GarrisonHold.SpottedWithinAttackClose(body, closeEnemy, closeAim))
			return false;

		if (!SoldierContact(agent) && !SquadContactOpen())
		{
			ClearHealCover(agent);
			return false;
		}

		return HoldHealCover(agent, now);
	}

	protected bool AtHealCover(AIAgent agent)
	{
		if (!agent || !m_mHealCover.Contains(agent))
			return false;

		IEntity body = agent.GetControlledEntity();
		if (!body || KK_AgentMove.CrossingObstacle(agent))
			return false;

		vector spot = m_mHealCover.Get(agent);
		if (FlatDistance(body.GetOrigin(), spot) > COVER_SNAP_REACH)
			return false;

		if (ObstacleBetweenCover(body, spot))
			return false;

		return HealSpotHidden(body, body.GetOrigin());
	}

	// In a fight he heals only on cover the threat cannot see, and only
	// while no close enemy is on him. Out of contact he can heal where
	// he stands. After a hit he stays on the fight until that wait ends.
	// Once that heal has started, contact and cover do not take it back.
	// A medic on a patient treats that man first.
	protected bool AttackHealReady(AIAgent agent)
	{
		if (!agent)
			return false;

		if (agent == m_Medic && m_MedicPatient && NeedsMedicHelp(m_MedicPatient))
			return KK_GarrisonHold.TreatingOther(agent);

		if (KK_GarrisonHold.HealStillOpen(agent) || KK_GarrisonHold.HealStarted(agent))
			return true;

		if (!KK_GarrisonHold.CanSelfHeal(agent))
			return false;

		if (!KK_GarrisonHold.HealAfterHitReady(agent))
			return false;

		IEntity body = agent.GetControlledEntity();
		if (!body)
			return false;

		IEntity closeEnemy;
		vector closeAim;
		if (KK_GarrisonHold.SpottedWithinAttackClose(body, closeEnemy, closeAim))
			return false;

		if (SoldierContact(agent) || SquadContactOpen())
			return AtHealCover(agent);

		return true;
	}

	// Runs him to hidden cover and holds him there. He does not shoot
	// from this spot. The bandage starts once he is on it.
	protected bool HoldHealCover(AIAgent agent, float now)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return true;

		if (SteerByPassage(agent, EMovementType.RUN, now))
			return true;

		bool healingHere = KK_GarrisonHold.HealStarted(body);

		if (!m_mHealCover.Contains(agent))
		{
			vector spot;
			if (healingHere || HealSpotHidden(body, body.GetOrigin()))
				spot = body.GetOrigin();
			else if (!PickHealCover(body, spot))
			{
				if (!HoldContactCover(agent, now))
					UseCoverHold(agent, now);
				return true;
			}

			m_mHealCover.Set(agent, spot);
			m_mHealCoverStillAt.Remove(agent);
		}

		vector goal = m_mHealCover.Get(agent);
		float gap = FlatDistance(body.GetOrigin(), goal);
		if (!healingHere && !HealSpotHidden(body, goal) && gap <= CoverStick())
		{
			if (HealSpotHidden(body, body.GetOrigin()))
			{
				goal = body.GetOrigin();
				m_mHealCover.Set(agent, goal);
				gap = 0;
			}
			else
			{
				ClearHealCover(agent);
				return true;
			}
		}

		if (healingHere)
			gap = 0;

		bool clearToSpot =
			gap <= CoverStick() &&
			!KK_AgentMove.CrossingObstacle(agent) &&
			!ObstacleBetweenCover(body, goal);
		bool arrived =
			healingHere ||
			(
				gap <= COVER_SNAP_REACH &&
				!KK_AgentMove.CrossingObstacle(agent) &&
				!ObstacleBetweenCover(body, goal)
			);
		// The run to heal cover is a normal cover run. A close enemy, or
		// a shot he still owes, plants him and he fights through, then
		// the same spot stays queued.
		if (!arrived && !healingHere)
		{
			IEntity closeEnemy;
			vector closeAim;
			bool closeThreat = KK_GarrisonHold.SpottedWithinAttackClose(body, closeEnemy, closeAim);
			bool shootFirst = closeThreat || ShotBeforeCover(agent, body, now);
			if (shootFirst)
			{
				KK_GarrisonHold.SetCoverScramble(body, false);
				KK_GarrisonHold.SetCoverApproach(body, false);
				KK_GarrisonHold.SetCoverSnap(body, false);
				KK_GarrisonHold.SetBoundSprint(body, false);
				KK_GarrisonHold.LockSprintMove(body, false);
				KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
				KK_GarrisonHold.PlantForContact(body);
				ApplyWeaponForSpeed(agent, EMovementType.IDLE);
				KK_GarrisonHold.RaiseAfterSprint(agent);
				KK_GarrisonHold.PressPerceivedEnemy(agent);
				if (OpenCoverDoor(agent, goal))
					return true;

				KK_GarrisonHold.SetCoverSprintGoal(body, goal);
				vector shootGoal = KK_AgentMove.PastObstacle(m_Group, body, goal);
				KK_GarrisonHold.SetCoverMoveGoal(body, shootGoal);
				if (
					!m_mHealCoverOrder.Contains(agent) &&
					KK_AgentMove.Issue(
						this,
						m_Group,
						agent,
						goal,
						m_mSoloHandlers,
						KK_AgentMove.EnterBuildingPriorityLevel(),
						EMovementType.SPRINT
					)
				)
					m_mHealCoverOrder.Set(agent, now);

				return true;
			}
		}

		if (!arrived)
		{
			if (
				!clearToSpot &&
				FlatSpeed(agent) <= 0.25 &&
				!KK_AgentMove.CrossingObstacle(agent)
			)
			{
				if (!m_mHealCoverStillAt.Contains(agent))
					m_mHealCoverStillAt.Set(agent, now);
				else if (now - m_mHealCoverStillAt.Get(agent) >= COVER_STUCK_ABORT_MS)
				{
					ClearHealCover(agent);
					return true;
				}
			}
			else
			{
				m_mHealCoverStillAt.Remove(agent);
			}

			// Same run as fighting cover. Close in, the sprint drops and
			// a combat move settles him on the spot. Farther out, he
			// combat-moves until the path is ready, then sprints if his
			// legs can. Injured legs stay on that combat move.
			bool wasScramble = KK_GarrisonHold.IsCoverScramble(body);
			EMovementType coverMoveSpeed = EMovementType.SPRINT;
			if (clearToSpot)
			{
				if (gap > 1.8)
					coverMoveSpeed = EMovementType.RUN;
				else
					coverMoveSpeed = EMovementType.WALK;

				KK_GarrisonHold.SetCoverScramble(body, false);
				KK_GarrisonHold.ClearSprintLook(body);
				KK_GarrisonHold.LockSprintMove(body, false);
				KK_GarrisonHold.ReleaseEngageFeet(agent);
				KK_GarrisonHold.SetPinned(body, false);
				KK_GarrisonHold.SetCoverApproach(body, true);
				SetContactStance(agent, ECharacterStance.STAND);
				ApplyWeaponForSpeed(agent, coverMoveSpeed);
				KK_AgentMove.SetWantedSpeed(agent, coverMoveSpeed);
				KK_GarrisonHold.SnapToCover(
					body,
					goal,
					CoverInterest(body),
					gap,
					ECharacterStance.STAND
				);
			}
			else
			{
				KK_GarrisonHold.SetCoverSprintGoal(body, goal);
				KK_GarrisonHold.SetCoverMoveGoal(body, KK_AgentMove.PastObstacle(m_Group, body, goal));

				bool sprint = KK_GarrisonHold.CanSprint(body) &&
					KK_GarrisonHold.CoverSprintPathReady(body, goal);
				if (!sprint)
				{
					coverMoveSpeed = EMovementType.RUN;
					KK_GarrisonHold.SetCoverScramble(body, false);
					KK_GarrisonHold.SetCoverSnap(body, false);
					KK_GarrisonHold.SetBoundSprint(body, false);
					KK_GarrisonHold.LockSprintMove(body, false);
					KK_GarrisonHold.SetCoverApproach(body, true);
					SetContactStance(agent, ECharacterStance.STAND);
					ApplyWeaponForSpeed(agent, EMovementType.RUN);
					KK_GarrisonHold.RaiseAfterSprint(agent);
					if (!KK_GarrisonHold.EngageHoldWeapon(body))
						SetWeapon(agent, true);
					KK_GarrisonHold.ReleaseEngageFeet(agent);
					KK_AgentMove.SetWantedSpeed(agent, EMovementType.RUN);

					if (OpenCoverDoor(agent, goal))
						return true;

					vector pathGoal = KK_AgentMove.PastObstacle(m_Group, body, goal);
					KK_GarrisonHold.SetCoverMoveGoal(body, pathGoal);
					SCR_ChimeraAIAgent pathSoldier = SCR_ChimeraAIAgent.Cast(agent);
					if (pathSoldier && pathSoldier.m_UtilityComponent)
						KK_GarrisonHold.SteerToward(
							pathSoldier.m_UtilityComponent,
							pathGoal,
							CoverInterest(body)
						);
				}
				else
				{
					KK_GarrisonHold.SetCoverSnap(body, false);
					KK_GarrisonHold.SetCoverScramble(body, true);
					KK_GarrisonHold.LockSprintMove(body, true);
					KK_GarrisonHold.ReleaseEngageFeet(agent);
					KK_GarrisonHold.SetPinned(body, false);
					KK_GarrisonHold.SetCoverApproach(body, true);
					SetContactStance(agent, ECharacterStance.STAND);
					KK_GarrisonHold.ReleasePerceivedEnemy(body, false);
					KK_GarrisonHold.ReleaseCombatAim(agent);
					ApplyWeaponForSpeed(agent, EMovementType.SPRINT);
					KK_GarrisonHold.FaceCoverSprint(body);
					KK_AgentMove.SetWantedSpeed(agent, EMovementType.SPRINT);
				}
			}

			if (OpenCoverDoor(agent, goal))
				return true;

			bool ordered = m_mHealCoverOrder.Contains(agent);
			bool modeFlipped = wasScramble != KK_GarrisonHold.IsCoverScramble(body);
			bool stalledOrIdle = !MoveBehaviorActive(agent) || FlatSpeed(agent) <= 0.25;
			bool due = !ordered ||
				modeFlipped ||
				(stalledOrIdle && now - m_mHealCoverOrder.Get(agent) >= KK_AgentMove.REISSUE_INTERVAL_MS);
			if (!due)
				return true;

			vector moveGoal = KK_AgentMove.PastObstacle(m_Group, body, goal);
			KK_GarrisonHold.SetCoverMoveGoal(body, moveGoal);
			if (
				KK_AgentMove.Issue(
					this,
					m_Group,
					agent,
					goal,
					m_mSoloHandlers,
					KK_AgentMove.EnterBuildingPriorityLevel(),
					coverMoveSpeed
				)
			)
			{
				m_mHealCoverOrder.Set(agent, now);
				if (KK_GarrisonHold.IsCoverScramble(body))
					KK_GarrisonHold.FaceCoverSprint(body);
			}
			return true;
		}

		CancelAgent(agent);
		KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
		KK_GarrisonHold.BrakeToZero(body);
		KK_GarrisonHold.SetCoverScramble(body, false);
		KK_GarrisonHold.SetCoverApproach(body, false);
		KK_GarrisonHold.SetCoverSnap(body, false);
		KK_GarrisonHold.SetBoundSprint(body, false);
		KK_GarrisonHold.LockSprintMove(body, false);
		KK_GarrisonHold.SetPinned(body, true);
		SetContactStance(agent, ECharacterStance.CROUCH);
		m_mHealCoverOrder.Remove(agent);
		return true;
	}

	protected void ClearHealCover(AIAgent agent)
	{
		if (!agent)
			return;

		m_mHealCover.Remove(agent);
		m_mHealCoverStillAt.Remove(agent);
		m_mHealCoverOrder.Remove(agent);
	}

	// Hidden from every known threat while crouched. He bandages in a
	// crouch, so a fence or low wall that covers that pose is enough.
	// Foliage does not count. A fighting lee that still sees the enemy
	// is not heal cover.
	protected bool HealSpotHidden(IEntity body, vector spot)
	{
		array<vector> threats = {};
		CollectHealThreats(body, threats);
		if (threats.IsEmpty())
			return false;

		foreach (vector threat : threats)
		{
			if (!HealRayBlocked(threat, spot, 1.15))
				return false;

			if (!HealRayBlocked(threat, spot, 0.75))
				return false;
		}

		return true;
	}

	protected void CollectHealThreats(IEntity body, notnull array<vector> threats)
	{
		vector seen;
		if (ContactThreat(body, seen))
			NoteHealThreat(threats, seen);

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent)
					continue;

				IEntity mate = agent.GetControlledEntity();
				if (!mate || mate == body)
					continue;

				if (ContactThreat(mate, seen))
					NoteHealThreat(threats, seen);
			}
		}

		if (threats.IsEmpty() && CoverThreat(body, seen))
			NoteHealThreat(threats, seen);
	}

	protected void NoteHealThreat(notnull array<vector> threats, vector threat)
	{
		foreach (vector known : threats)
		{
			if (FlatDistance(known, threat) < 2)
				return;
		}

		threats.Insert(threat);
	}

	protected bool HealRayBlocked(vector threat, vector spot, float height)
	{
		vector eye = threat + Vector(0, 1.6, 0);
		vector aim = spot + Vector(0, height, 0);
		vector delta = aim - eye;
		float dist = delta.Length();
		if (dist <= 0.4)
			return false;

		delta = delta / dist;
		IEntity hit;
		float hitDist = RayCoverSegment(eye, delta, dist - 0.25, hit);
		if (hitDist < 0)
			return false;

		string material = m_CoverTrace.TraceMaterial;
		if (CoverNameIsFoliage(hit, material) || CoverNameIsRoad(hit, material))
			return false;

		return true;
	}

	// Nearest solid lee the threat cannot see. A spot he could shoot
	// from is ignored unless that same spot is fully hidden.
	protected bool PickHealCover(IEntity body, out vector spot)
	{
		spot = body.GetOrigin();
		vector threat;
		if (!CoverThreat(body, threat))
			return false;

		float reach = Math.Max(CoverRadius() * 3, 30);
		vector origin = body.GetOrigin();
		vector toThreat = threat - origin;
		toThreat[1] = 0;
		float threatDist = toThreat.Length();
		if (threatDist > 0.5)
			toThreat = toThreat / threatDist;

		bool found = false;
		float best = 0;
		for (int step = 0; step < 16; step++)
		{
			float angle = (Math.PI2 * step) / 16;
			vector dir = Vector(Math.Sin(angle), 0, Math.Cos(angle));
			float distance;
			int kind = ProbeCoverKind(origin, dir, reach, distance);
			if (kind < 2)
				continue;

			vector hit = origin + (dir * distance);
			hit[1] = origin[1];
			vector candidate;
			if (!HealLeeSpot(body, origin, hit, threat, candidate))
				continue;

			float run = FlatDistance(origin, candidate);
			if (run > 0.5 && threatDist > 0.5)
			{
				vector moveDelta = candidate - origin;
				moveDelta[1] = 0;
				float moveToward = vector.Dot(moveDelta / run, toThreat);
				float candThreatDist = FlatDistance(candidate, threat);
				if (moveToward > 0.5 && run > 2 && (candThreatDist < CloseRange() || run >= threatDist * 0.85))
					continue;
			}

			if (found && run >= best)
				continue;

			best = run;
			spot = candidate;
			found = true;
		}

		return found;
	}

	protected bool HealLeeSpot(IEntity body, vector origin, vector hit, vector threat, out vector spot)
	{
		spot = origin;
		vector hitToThreat = threat - hit;
		hitToThreat[1] = 0;
		if (hitToThreat.Length() <= 0.5)
			return false;

		hitToThreat.Normalize();
		vector side = Vector(-hitToThreat[2], 0, hitToThreat[0]);
		bool found = false;
		float best = 0;

		for (int i = 0; i < 6; i++)
		{
			float back = 1.35;
			float slide = 0;
			if (i == 1 || i == 4 || i == 5)
				back = 3.2;
			if (i == 2 || i == 4)
				slide = 2.5;
			if (i == 3 || i == 5)
				slide = -2.5;

			vector raw = hit - (hitToThreat * back) + (side * slide);
			raw[1] = origin[1];
			vector candidate;
			if (!m_Pathfinding || !m_Pathfinding.GetClosestPositionOnNavmesh(raw, Vector(2, 2, 2), candidate))
				continue;

			vector fromHit = candidate - hit;
			fromHit[1] = 0;
			if (vector.Dot(fromHit, hitToThreat) > 0.4)
				continue;

			if (!HealSpotHidden(body, candidate))
				continue;

			float run = FlatDistance(origin, candidate);
			if (found && run >= best)
				continue;

			best = run;
			spot = candidate;
			found = true;
		}

		return found;
	}

	// Prep drops the rifle and stands him up. The healing state starts
	// only after that, and then the step stays held until the heal ends.
	protected bool HoldSelfHeal(AIAgent agent, KK_AttackMover mover, float now)
	{
		if (!agent || !KK_GarrisonHold.HealHolding(agent))
			return false;

		if (mover)
		{
			mover.m_sFeet = "healing, holding the step";
			HoldEngageMove(agent, mover, now);
		}

		KK_GarrisonHold.HoldForHeal(agent);
		KK_GarrisonHold.TickCustomHeal(agent);
		return true;
	}

	// Freeze the step, pause, and stuck clocks for one soldier. The plant
	// is not an arrival and not a pathing stall.
	protected void HoldEngageMove(AIAgent agent, KK_AttackMover mover, float now)
	{
		if (!mover)
			return;

		IEntity body;
		if (agent)
			body = agent.GetControlledEntity();
		if (body)
		{
			mover.m_vStillPosition = body.GetOrigin();
			mover.m_fStillSince = now;
			mover.m_fBestGoalDist = FlatDistance(body.GetOrigin(), mover.m_vGoal);
			mover.m_fBestPathDist = -1;
		}

		if (mover.m_bPaused && m_fEvalDt > 0)
			mover.m_fPauseSince = mover.m_fPauseSince + m_fEvalDt;
	}

	// True when any fighter in the pair is planted by engage. Freezes the
	// pair pause, stuck, and handoff clocks for that stretch.
	protected bool HoldEngagePair(notnull KK_AttackPair pair, float now)
	{
		bool hold = false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (KK_GarrisonHold.HealHolding(agent) || !EngagePlantHolds(agent))
				continue;

			hold = true;
			HoldEngageMove(agent, MoverFor(agent), now);
		}

		if (!hold)
			return false;

		HoldEngagePairClocks(pair, now);
		return true;
	}

	protected void HoldEngagePairClocks(notnull KK_AttackPair pair, float now)
	{
		pair.m_vStillPosition = PairCenter(pair);
		pair.m_fStillSince = now;

		if (m_fEvalDt <= 0)
			return;

		if (pair.m_bPaused)
			pair.m_fPauseSince = pair.m_fPauseSince + m_fEvalDt;

		if (pair.m_fFirstStopAt > 0)
			pair.m_fFirstStopAt = pair.m_fFirstStopAt + m_fEvalDt;
	}

	// The stay reissue waits on wall time. Push that start forward for the
	// plant so he does not step off the moment it ends. The cover rotate
	// clock is left alone: it is how long he has been in this spot.
	protected void HoldEngageCover(AIAgent agent, float now)
	{
		if (!agent || m_fEvalDt <= 0)
			return;

		if (m_mCoverAt.Contains(agent))
			m_mCoverAt.Set(agent, m_mCoverAt.Get(agent) + m_fEvalDt);
	}

	protected void IssueSettledStay(notnull AIAgent agent, float now)
	{
		IEntity body = agent.GetControlledEntity();
		if (!body)
			return;

		KK_AgentMove.Issue(
			this,
			m_Group,
			agent,
			body.GetOrigin(),
			m_mSoloHandlers,
			KK_AgentMove.PRIORITY_LEVEL,
			EMovementType.WALK
		);
		ApplyWeaponForSpeed(agent, EMovementType.WALK);
		m_mSettledAt.Set(agent, now);
	}

	protected void LookAgentDownLane(notnull AIAgent agent, vector axis)
	{
		if (!agent.GetControlledEntity())
			return;

		if (axis.Length() < 0.01)
			return;

		vector eye = agent.GetControlledEntity().GetOrigin() + Vector(0, 1.6, 0);
		LookAt(agent, eye + (axis * SCAN_AHEAD), LANE_LOOK);
	}

	protected void ForgetPairSettled(notnull KK_AttackPair pair)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (agent && m_mSettledAt.Contains(agent))
				m_mSettledAt.Remove(agent);
		}
	}

	protected void ReleaseSettled()
	{
		if (m_mSettledAt.Count() == 0)
			return;

		array<AIAgent> waiting = {};
		for (int i = 0; i < m_mSettledAt.Count(); i++)
			waiting.Insert(m_mSettledAt.GetKey(i));

		foreach (AIAgent agent : waiting)
		{
			if (!agent)
				continue;

			IEntity body = agent.GetControlledEntity();
			if (body)
				KK_GarrisonHold.SetPinned(body, false);
		}

		m_mSettledAt.Clear();
	}

	// The pair that is not sprinting. Feet stay put. Anyone he can already
	// see is shot by the contact routine, which does not wait on the attack.
	protected void CoverHold(notnull KK_AttackPair pair, float now)
	{
		// The cancel and the stay cannot share a frame. The cancel is for this
		// order, and it can drop a move that was queued after it.
		bool started = !pair.m_bHolding;
		if (started)
			BeginHold(pair);

		SetPairCrouch(pair, true);

		if (
			!started &&
			now - pair.m_fLastOrderAt >= KK_AgentMove.REISSUE_INTERVAL_MS
		)
			IssueStay(pair, now);

		// After the stay order, so a walk speed does not clear the lock.
		SetPairPinned(pair, true);
		HoldContact(pair);
	}

	// Under the normal attack. It keeps him from wandering when he has no
	// target. It does not beat the attack, so a living enemy still gets shot.
	protected void IssueStay(notnull KK_AttackPair pair, float now)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity() || IsReleased(agent) || AtPointCover(agent))
				continue;

			if (ServingTreatment(agent))
				continue;

			if (HoldHealOrCover(agent, MoverFor(agent), now))
				continue;

			if (SteerByPassage(agent, EMovementType.WALK, now))
				continue;

			KK_AgentMove.Issue(
				this,
				m_Group,
				agent,
				agent.GetControlledEntity().GetOrigin(),
				m_mSoloHandlers,
				KK_AgentMove.PRIORITY_LEVEL,
				EMovementType.WALK
			);
			ApplyWeaponForSpeed(agent, EMovementType.WALK);
		}

		pair.m_fLastOrderAt = now;
	}

	protected void SetPairPinned(notnull KK_AttackPair pair, bool pinned)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || IsReleased(agent) || AtPointCover(agent) || ServingTreatment(agent))
				continue;

			if (PassageSteering(agent))
				continue;

			if (KK_GarrisonHold.HealHolding(agent))
				continue;

			IEntity body = agent.GetControlledEntity();
			if (!body)
				continue;

			KK_GarrisonHold.SetPinned(body, pinned);
		}
	}

	// With nobody there, the head stays down the lane. A man in the fight
	// keeps the rifle on him.
	protected void HoldContact(notnull KK_AttackPair pair)
	{
		vector axis;
		vector right;
		bool haveAxis = BuildAxis(axis, right);

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || IsReleased(agent) || ServingTreatment(agent))
				continue;
				LookAgentDownLane(agent, axis);
		}
	}

	protected void ClearHoldFight(notnull KK_AttackPair pair)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent)
				continue;

			KK_GarrisonHold.SetReturnFire(agent, false);
		}
	}

	protected float ReturnDistance()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 40;

		return mode.KK_GetTakeCoverReturn();
	}

	// He is inside the finish distance and the attack has a target.
	// The push lets him go, and the attack takes the fight from here.
	// The engage look is left in place. This handoff only gives up the move.
	protected void YieldSoldier(AIAgent agent)
	{
		if (!agent)
			return;

		CancelAgent(agent);
		KK_GarrisonHold.SetRecalled(agent, false);
		KK_GarrisonHold.SetMoveFire(agent, false);

		IEntity body = agent.GetControlledEntity();
		if (body)
			KK_GarrisonHold.SetPinned(body, false);

		if (m_mSettledAt.Contains(agent))
			m_mSettledAt.Remove(agent);

		if (m_mCoverAt.Contains(agent))
			m_mCoverAt.Remove(agent);

		if (m_mCoverHold.Contains(agent))
			m_mCoverHold.Remove(agent);

		m_mReturnFireSince.Remove(agent);
		m_CoverRotating.RemoveItem(agent);
		if (body)
		{
			KK_GarrisonHold.SetCoverScramble(body, false);
			KK_GarrisonHold.ReleaseEngageFeet(agent);
		}

		ApplyWeaponForSpeed(agent, EMovementType.IDLE);
		SetCrouch(agent, false);
		if (!KK_GarrisonHold.PerceivedFireActive(agent))
			CancelLook(agent);
	}

	protected void WalkSoldierBack(
		AIAgent agent,
		notnull KK_AttackPair pair,
		float now)
	{
		if (!agent)
			return;

		if (SteerByPassage(agent, EMovementType.RUN, now))
			return;

		if (
			m_mReturnAt.Contains(agent) &&
			now - m_mReturnAt.Get(agent) < KK_AgentMove.REISSUE_INTERVAL_MS
		)
			return;

		IEntity body = agent.GetControlledEntity();
		if (body)
			KK_GarrisonHold.SetPinned(body, false);

		// The mod stays on for anyone still at the point. This run has to
		// stay selected over that fight, or he stops and shoots instead.
		vector backTo = m_vTarget;
		vector backWall;
		int backKind;
		if (body && m_mContactCover.Contains(agent))
			backTo = m_mContactCover.Get(agent);
		else if (body && PickContactCover(body, backTo, backWall, backKind, 0, 0, false, 0))
		{
			m_mContactCover.Set(agent, backTo);
			m_mContactWall.Set(agent, backWall);
			m_mContactKind.Set(agent, backKind);
		}

		EMovementType returnSpeed = DynamicAttackSpeed(agent, EMovementType.RUN, backTo, now);

		KK_AgentMove.Issue(
			this,
			m_Group,
			agent,
			backTo,
			m_mSoloHandlers,
			KK_AgentMove.SprintPriorityLevel(),
			returnSpeed
		);
		ApplyWeaponForSpeed(agent, returnSpeed);
		KK_GarrisonHold.SetRecalled(agent, true);
		SetCrouch(agent, false);
		m_mReturnAt.Set(agent, now);
	}

	// A man who has reached the point leaves the push on his own. The men
	// still short of it keep bounding. Once the attack has a target he is
	// handed over. Until then he walks to cover beside the point. Attack
	// engage keeps running in both of those, until the order ends.
	protected void UpdateArrivals(float now)
	{
		bool fight = CoverFightHolds(now);

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent || !agent.GetControlledEntity() || ServingTreatment(agent))
					continue;

				if (HoldHealOrCover(agent, MoverFor(agent), now))
					continue;

				if (SteerByPassage(agent, EMovementType.RUN, now))
					continue;

				ReleaseCoverHold(agent);

				float distance = FlatDistance(
					agent.GetControlledEntity().GetOrigin(),
					m_vTarget
				);

				if (IsReleased(agent))
				{
					if (distance > ReturnDistance())
					{
						if (EngagePlantHolds(agent))
						{
							SlideAgentClock(m_mReturnAt, agent);
							continue;
						}

						WalkSoldierBack(agent, pair, now);
						continue;
					}

					if (m_mReturnAt.Contains(agent))
					{
						if (
							distance > Arrival() &&
							!ReachedDestination(agent.GetControlledEntity().GetOrigin())
						)
							continue;

						m_mReturnAt.Remove(agent);
						if (fight)
						{
							if (!KK_GarrisonHold.AttackEngageEnabled())
							{
								YieldSoldier(agent);
								continue;
							}

							PlantFightCover(agent, now);
							continue;
						}

						m_Released.RemoveItem(agent);
					}
					else if (fight)
					{
						if (!KK_GarrisonHold.AttackEngageEnabled())
						{
							YieldSoldier(agent);
							continue;
						}

						PlantFightCover(agent, now);
						continue;
					}
					else if (distance <= CoverRadius() || m_mContactCover.Contains(agent))
					{
						m_Released.RemoveItem(agent);
					}
					else
					{
						continue;
					}
				}

				if (IsReleased(agent))
					continue;

				// Inside the finish distance he starts. A man already on his
				// lane is there too, even when that lane sits outside the
				// flat radius. Once he has a spot he keeps running to it.
				if (
					!ReachedDestination(agent.GetControlledEntity().GetOrigin()) &&
					!m_mContactCover.Contains(agent)
				)
					continue;

				// A fight at the point belongs to the attack, including men
				// whose own cover is blocking the shot. The plant would
				// freeze them there.
				if (fight)
				{
					// Engage off hands the whole fight to the base attack.
					// Engage on keeps every man on the cover hold, including
					// one who has no contact of his own.
					if (!KK_GarrisonHold.AttackEngageEnabled())
					{
						YieldSoldier(agent);
						NoteReleased(agent);
						continue;
					}

					PlantFightCover(agent, now);
					continue;
				}

				SeekPointCover(agent, pair, now);
			}
		}
	}

	// True while someone at the order can fight, and for a short time
	// after that stops. Cover rotation waits that out.
	protected bool CoverFightHolds(float now)
	{
		if (SquadInFight())
		{
			m_bCoverFought = true;
			m_fFightClearSince = 0;
			return true;
		}

		if (!m_bCoverFought)
			return false;

		if (m_fFightClearSince <= 0)
			m_fFightClearSince = now;

		if (now - m_fFightClearSince < FIGHT_CLEAR_MS)
			return true;

		m_bCoverFought = false;
		m_fFightClearSince = 0;
		return false;
	}

	protected bool SquadInFight()
	{
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent || !agent.GetControlledEntity())
					continue;

				if (HasCombatTarget(agent))
					return true;

				if (KK_GarrisonHold.PerceivedFireActive(agent))
					return true;
			}
		}

		return false;
	}

	// A living target, including one the light check has not accepted yet.
	// That check fails while he is planted against cover, and waiting on
	// it is what left him stuck there.
	protected bool HasCombatTarget(AIAgent agent)
	{
		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(agent);
		if (!soldier || !soldier.m_UtilityComponent)
			return false;

		if (!soldier.m_UtilityComponent.m_CombatComponent)
			return false;

		BaseTarget target =
			soldier.m_UtilityComponent.m_CombatComponent.GetCurrentTarget();
		return KK_GarrisonHold.IsLivingTarget(target);
	}

	protected bool IsReleased(AIAgent agent)
	{
		return agent && m_Released.Contains(agent);
	}

	// True while someone handed to the attack is still on the point.
	// A man being walked back does not take the mod off the others.
	// Men still on the way do not hold this back. If every handed man
	// is on the way back, the mod waits until one of them is in again.
	bool ReleasedToFight()
	{
		if (!IsTakeCover() && !m_bAtPoint)
			return false;

		bool any = false;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!IsReleased(agent) || !agent.GetControlledEntity())
					continue;

				if (m_mReturnAt.Contains(agent))
					continue;

				float distance = FlatDistance(
					agent.GetControlledEntity().GetOrigin(),
					m_vTarget
				);
				if (distance > ReturnDistance())
					continue;

				any = true;
			}
		}

		return any;
	}

	// Inside the finish distance, or already on his way to a cover past it.
	// Not handed to the attack. The bound leaves him alone.
	protected bool AtPointCover(AIAgent agent)
	{
		if (!IsTakeCover() || IsReleased(agent) || !agent || !agent.GetControlledEntity())
			return false;

		if (m_mContactCover.Contains(agent))
			return true;

		return ReachedDestination(agent.GetControlledEntity().GetOrigin());
	}

	// Last tick's cover hold. The hold sets it again when he is still there.
	protected void ReleaseCoverHold(AIAgent agent)
	{
		if (!agent)
			return;

		IEntity body = agent.GetControlledEntity();
		KK_GarrisonHold.SetCoverApproach(body, false);
		KK_GarrisonHold.SetCoverSnap(body, false);
		KK_GarrisonHold.SetPinned(body, false);
	}

	// Cover hold for a man at the point. His own contact uses the contact
	// bookkeeping. Anyone else still takes the same cover.
	protected void PlantFightCover(AIAgent agent, float now)
	{
		if (!agent)
			return;

		m_Released.RemoveItem(agent);
		if (HoldHealOrCover(agent, MoverFor(agent), now))
			return;

		if (!IsTakeCover() && HoldContactCover(agent, now))
			return;

		UseCoverHold(agent, now);
	}

	// At the destination. Same cover search as a man who is in contact.
	protected void SeekPointCover(
		AIAgent agent,
		notnull KK_AttackPair pair,
		float now)
	{
		if (!agent || !agent.GetControlledEntity())
			return;

		if (HoldHealOrCover(agent, MoverFor(agent), now))
			return;

		if (EngagePlantHolds(agent))
			HoldEngageCover(agent, now);

		UseCoverHold(agent, now);
	}


	protected bool RunnerIsLive()
	{
		KK_AttackPair runner = PairAt(m_iRunner);
		if (!runner || !PairAlive(runner))
			return false;

		return !PairAtTarget(runner);
	}

	protected int NextRunner(int from)
	{
		int count = m_aPairs.Count();

		for (int step = 1; step <= count; step++)
		{
			int index = Math.Mod(from + step, count);
			KK_AttackPair pair = PairAt(index);
			if (!pair || !PairAlive(pair))
				continue;

			if (PairAtTarget(pair))
				continue;

			return index;
		}

		return -1;
	}

	// While some pair is engaging, the sprint stays with a pair that is not.
	protected int NextBoundRunner(int from)
	{
		if (IsTakeCover() || !KK_GarrisonHold.AttackEngageEnabled() || !AnyIdlePair())
			return NextRunner(from);

		return NextFreeRunner(from);
	}

	protected int NextFreeRunner(int from)
	{
		int count = m_aPairs.Count();

		for (int step = 1; step <= count; step++)
		{
			int index = Math.Mod(from + step, count);
			KK_AttackPair pair = PairAt(index);
			if (!pair || !PairAlive(pair) || PairAtTarget(pair))
				continue;

			if (PairEngaging(pair) || PairResumeWait(pair))
				continue;

			if (PairBeyondHeld(pair))
				continue;

			return index;
		}

		return -1;
	}

	protected bool AnyIdlePair()
	{
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair || !PairAlive(pair) || PairAtTarget(pair))
				continue;

			if (!PairEngaging(pair))
				return true;
		}

		return false;
	}

	protected int LivePairCount()
	{
		int count = 0;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (pair && PairAlive(pair))
				count++;
		}

		return count;
	}

	protected bool HasLivingTarget(AIAgent agent)
	{
		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(agent);
		if (!soldier || !soldier.m_UtilityComponent)
			return false;

		if (!soldier.m_UtilityComponent.m_CombatComponent)
			return false;

		// Attack engage owns the shot. A combat-component target the light
		// check rejected is not a reason to hold the lane look.
		BaseTarget target =
			soldier.m_UtilityComponent.m_CombatComponent.GetCurrentTarget();
		if (!KK_GarrisonHold.IsLivingTarget(target))
			return false;

		// The ray reached him and the light check still rejected him.
		// He is not a contact, so the push does not stop on him.
		if (KK_GarrisonHold.BlockedByConditions(agent.GetControlledEntity(), target))
			return false;

		return true;
	}

	protected bool AttackDisableCollisionOn()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return false;

		return mode.KK_GetAttackDisableCollision();
	}

	protected bool PassageHandlesDoors()
	{
		return false;
	}

	protected bool HavePassageOrder(AIAgent agent, out KK_PassageOrder order)
	{
		order = null;
		if (!m_bPassageOn || !m_mPassageOrders || !agent)
			return false;

		return m_mPassageOrders.Find(agent, order) && order;
	}

	protected bool PassageSteering(AIAgent agent)
	{
		KK_PassageOrder order;
		if (!HavePassageOrder(agent, order))
			return false;

		return order.m_bOverride || order.m_bHoldTimers;
	}

	protected bool PairPassageSteering(notnull KK_AttackPair pair)
	{
		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (PassageSteering(agent))
				return true;
		}

		return false;
	}

	protected void ResolveAttackPassage()
	{
		if (!AttackDisableCollisionOn())
		{
			if (m_bPassageOn)
				ReleaseAttackPassage();

			m_bPassageOn = false;
			m_mPassageOrders = null;
			return;
		}

		m_bPassageOn = true;
		if (!m_mPassageOrders)
			m_mPassageOrders = new map<AIAgent, ref KK_PassageOrder>();

		array<ref KK_PassageSoldier> soldiers = {};
		CollectAttackPassageSoldiers(soldiers);
		KK_Passage.ResolveCollision(soldiers, m_mPassageOrders);
	}

	protected void CollectAttackPassageSoldiers(
		notnull array<ref KK_PassageSoldier> soldiers)
	{
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!CanFight(agent))
					continue;

				IEntity body = agent.GetControlledEntity();
				vector goal = body.GetOrigin();
				WantedGoal(agent, pair, goal);

				bool settled =
					IsReleased(agent) ||
					AtPointCover(agent) ||
					ServingTreatment(agent) ||
					KK_GarrisonHold.HealHolding(agent) ||
					m_mSettledAt.Contains(agent);

				KK_AttackMover mover = MoverFor(agent);
				if (mover.m_bArrived || mover.m_bPaused)
					settled = true;

				if (pair.m_bHolding || pair.m_bPaused || pair.m_bArrived)
					settled = true;

				soldiers.Insert(new KK_PassageSoldier(agent, goal, settled));
			}
		}
	}

	// Attack keeps its own feet. Disable collision only drops character collision.
	protected bool SteerByPassage(
		AIAgent agent,
		EMovementType speed,
		float now)
	{
		return false;
	}

	protected bool PassageDoorWait(notnull AIAgent agent)
	{
		float now = 0;
		if (GetGame() && GetGame().GetWorld())
			now = GetGame().GetWorld().GetWorldTime();

		if (!SteerByPassage(agent, EMovementType.WALK, now))
			return false;

		KK_AgentMove.SetWantedSpeed(agent, EMovementType.WALK);
		ApplyWeaponForSpeed(agent, EMovementType.WALK);
		return true;
	}

	protected void IssuePassageMove(
		notnull AIAgent agent,
		notnull KK_PassageOrder order,
		EMovementType speed,
		float now)
	{
		if (!agent.GetControlledEntity())
			return;

		if (order.m_bOverride && order.m_bWalk)
			speed = EMovementType.WALK;
		else if (order.m_bOverride && speed == EMovementType.IDLE)
			speed = EMovementType.RUN;

		float priority = KK_AgentMove.EnterBuildingPriorityLevel();
		if (IsTakeCover() && speed == EMovementType.SPRINT)
			priority = KK_AgentMove.SprintPriorityLevel();
		else if (IsTakeCover())
			priority = KK_AgentMove.AbsolutePriorityLevel();

		if (speed != EMovementType.SPRINT)
		{
			KK_GarrisonHold.SetBoundSprint(agent, false);
			KK_GarrisonHold.SetCoverScramble(agent.GetControlledEntity(), false);
		}

		if (
			!KK_AgentMove.Issue(
				this,
				m_Group,
				agent,
				order.m_vMoveTo,
				m_mSoloHandlers,
				priority,
				speed
			)
		)
		{
			return;
		}

		KK_AttackMover mover = MoverFor(agent);
		mover.m_fLastOrderAt = now;
		SetCrouch(agent, false);
		ApplyWeaponForSpeed(agent, speed);
	}

	protected void ReleaseAttackPassage()
	{
		for (int i = 0; i < m_mPairOf.Count(); i++)
		{
			AIAgent agent = m_mPairOf.GetKey(i);
			if (agent)
				KK_Passage.ReleasePass(agent);
		}

		m_bPassageOn = false;
		m_mPassageOrders = null;
	}

	protected void RefreshPairs()
	{
		array<AIAgent> agents = {};
		if (m_Group)
			m_Group.GetAgents(agents);

		foreach (AIAgent agent : agents)
		{
			if (!agent || !agent.GetControlledEntity())
				continue;

			KK_GarrisonHold.SetAdvancing(agent, true);
			KK_GarrisonHold.SetAttackSearch(agent, true);
			KK_PerceptionBoost.ApplyRecognition(agent, m_mPerceptionFactors);

			if (m_mPairOf.Contains(agent))
				continue;

			int pairIndex = OpenPair();
			m_mPairOf.Set(agent, pairIndex);
			EnsurePair(pairIndex);
			KK_GarrisonHold.NoteOrderSoldier(agent);
			KK_GarrisonHold.ReleaseFollowLocks(agent);
		}

		array<AIAgent> gone = {};
		for (int i = 0; i < m_mPairOf.Count(); i++)
		{
			AIAgent agent = m_mPairOf.GetKey(i);
			if (!agent || !agent.GetControlledEntity())
				gone.Insert(agent);
		}

		foreach (AIAgent agent : gone)
		{
			if (agent)
			{
				IEntity body = agent.GetControlledEntity();
				if (body)
					KK_GarrisonHold.SetPinned(body, false);

				KK_Passage.ReleasePass(agent);
				KK_PerceptionBoost.RestoreRecognition(agent, m_mPerceptionFactors);
				KK_GarrisonHold.SetAttackSearch(agent, false);
				KK_GarrisonHold.SetBoundSprint(agent, false);
				KK_GarrisonHold.SetRecalled(agent, false);
				KK_GarrisonHold.SetAdvancing(agent, false);
			}

			m_mPairOf.Remove(agent);
			if (m_mMovers.Contains(agent))
				m_mMovers.Remove(agent);
			if (m_mDoors.Contains(agent))
				m_mDoors.Remove(agent);
			if (m_mSettledAt.Contains(agent))
				m_mSettledAt.Remove(agent);
			if (m_Released.Contains(agent))
				m_Released.RemoveItem(agent);
			if (m_mReturnAt.Contains(agent))
				m_mReturnAt.Remove(agent);
		}

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (pair && pair.m_aAgents)
				pair.m_aAgents.Clear();
		}

		for (int i = 0; i < m_mPairOf.Count(); i++)
		{
			AIAgent agent = m_mPairOf.GetKey(i);
			int index = m_mPairOf.GetElement(i);
			KK_AttackPair pair = EnsurePair(index);
			if (pair && agent)
				pair.m_aAgents.Insert(agent);
		}
	}

	protected int OpenPair()
	{
		for (int i = 0; i < m_aPairs.Count(); i++)
		{
			if (PairSize(i) < 2)
				return i;
		}

		return m_aPairs.Count();
	}

	protected int PairSize(int index)
	{
		int count = 0;

		for (int i = 0; i < m_mPairOf.Count(); i++)
		{
			if (m_mPairOf.GetElement(i) == index)
				count++;
		}

		return count;
	}

	protected KK_AttackPair EnsurePair(int index)
	{
		while (m_aPairs.Count() <= index)
		{
			KK_AttackPair created = new KK_AttackPair();
			created.m_iIndex = m_aPairs.Count();
			created.m_iSide = 1;
			m_aPairs.Insert(created);
		}

		return m_aPairs[index];
	}

	protected KK_AttackPair PairAt(int index)
	{
		if (index < 0 || index >= m_aPairs.Count())
			return null;

		return m_aPairs[index];
	}

	protected bool PairAlive(KK_AttackPair pair)
	{
		if (!pair)
			return false;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (agent && agent.GetControlledEntity())
				return true;
		}

		return false;
	}

	protected bool HasSoldiers()
	{
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (PairAlive(pair))
				return true;
		}

		return false;
	}

	protected vector PairCenter(notnull KK_AttackPair pair)
	{
		vector sum = "0 0 0";
		int count = 0;

		foreach (AIAgent agent : pair.m_aAgents)
		{
			if (!agent || !agent.GetControlledEntity())
				continue;

			sum = sum + agent.GetControlledEntity().GetOrigin();
			count++;
		}

		if (count == 0)
			return m_vOrigin;

		return sum * (1.0 / count);
	}

	protected void CaptureOrigin()
	{
		m_vTarget = m_AttackWaypoint.GetOrigin();
		vector sum = "0 0 0";
		int count = 0;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent || !agent.GetControlledEntity())
					continue;

				sum = sum + agent.GetControlledEntity().GetOrigin();
				count++;
			}
		}

		if (count == 0)
			m_vOrigin = m_vTarget;
		else
			m_vOrigin = sum * (1.0 / count);

		m_bOriginSet = true;
	}

	protected bool BuildAxis(out vector axis, out vector right)
	{
		axis = "0 0 1";
		right = "1 0 0";

		vector flat = m_vTarget - m_vOrigin;
		flat[1] = 0;
		if (flat.Length() < 0.5)
			return false;

		flat.Normalize();
		axis = flat;
		right = Vector(-axis[2], 0, axis[0]);
		return true;
	}

	protected string PaceName(KK_EAttackPace pace)
	{
		if (pace == KK_EAttackPace.BOUND)
			return "bound";
		if (pace == KK_EAttackPace.TAKE_COVER)
			return "take cover";

		return "advance";
	}

	protected string CoverSeekName()
	{
		if (SeekCoverTowardPoint())
			return "the point";

		return "the threat";
	}

	// Same text as the combat log and the first line of the attack panel.
	protected string SoldierName(AIAgent agent)
	{
		if (!agent)
			return "?";

		return KK_GarrisonHold.SoldierLabel(agent.GetControlledEntity());
	}

	// The short reason over his head. Printed when it changes, so a hold
	// that lasts many evaluations is one line.
	protected void LogSoldierReasons()
	{
		if (!SCR_BaseGameMode.KK_LogEnabled())
			return;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent || !agent.GetControlledEntity())
					continue;

				string why = ThoughtLine(agent, pair);
				why.Replace("\n", " | ");
				LogSoldierOnce(
					agent,
					why,
					string.Format(
						"KK: Attack %1 pair %2 %3",
						SoldierName(agent),
						pair.m_iIndex,
						why
					)
				);
			}
		}
	}

	protected void LogSoldierOnce(AIAgent agent, string key, string line)
	{
		if (!agent || !SCR_BaseGameMode.KK_LogEnabled())
			return;

		if (m_mLogNote.Contains(agent) && m_mLogNote.Get(agent) == key)
			return;

		m_mLogNote.Set(agent, key);
		Print(line);
	}

	protected void NoteReleased(AIAgent agent)
	{
		if (!agent)
			return;

		bool already = m_Released.Contains(agent);
		m_Released.Insert(agent);
		if (already || !SCR_BaseGameMode.KK_LogEnabled())
			return;

		PrintFormat("KK: Attack %1 released at the point", SoldierName(agent));
	}

	protected void NotePaceChange()
	{
		if (!m_AttackWaypoint)
			return;

		KK_EAttackPace pace = m_AttackWaypoint.GetPace();
		if (m_bPaceSet && pace == m_eApplied)
			return;

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat("KK: Attack pace %1", PaceName(pace));

		m_bPaceSet = true;
		m_eApplied = pace;
		m_iRunner = 0;
		m_bAtPoint = false;
		m_mStanceAsk.Clear();
		m_mStanceAskAt.Clear();
		m_mMovers.Clear();
		m_Released.Clear();
		m_mReturnAt.Clear();
		m_mCoverAt.Clear();
		m_mCoverHold.Clear();
		m_mCoverMissAt.Clear();
		m_mCoverDetourAt.Clear();
		m_mCoverDetourCool.Clear();
		m_mCoverStillAt.Clear();
		m_mCoverPathWaitAt.Clear();
		m_mCoverPathWaitSpot.Clear();
		m_mDynamicSpeed.Clear();
		m_mNearbyCover.Clear();
		m_mNearbyCoverAt.Clear();
		m_mNearbyCoverPos.Clear();
		m_mShotCoverAt.Clear();
		m_mShotSearchAt.Clear();
		m_mReturnFireSince.Clear();
		m_CoverRotating.Clear();
		m_BarrelStand.Clear();
		m_BarrelBackoff.Clear();
		m_mBarrelObstructAt.Clear();
		m_mBarrelBackoffs.Clear();
		m_mBarrelBackoffCool.Clear();
		m_mContactCover.Clear();
		m_mHealCover.Clear();
		m_mHealCoverStillAt.Clear();
		m_mHealCoverOrder.Clear();
		m_mLeftCover.Clear();
		m_mLeftCoverAt.Clear();
		m_mContactWall.Clear();
		m_mContactKind.Clear();
		m_mPostBuilding.Clear();
		m_mPostIndex.Clear();
		m_mContactOrder.Clear();
		m_WasContact.Clear();
		m_mSeenAt.Clear();
		m_mRegroupAt.Clear();
		m_bCoverFought = false;
		m_fFightClearSince = 0;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				KK_GarrisonHold.SetRecalled(agent, false);
				if (agent && agent.GetControlledEntity())
					KK_GarrisonHold.SetBarrelBackoff(agent.GetControlledEntity(), false);
			}

			pair.m_bHasGoal = false;
			pair.m_bRegroup = false;
			pair.m_fRegroupSince = 0;
			pair.m_bHolding = false;
			pair.m_bPaused = false;
			pair.m_bArrived = false;
			SetPairPinned(pair, false);
			ForgetPairSettled(pair);
			pair.m_fProgressBoost = 0;
			pair.m_iNudges = 0;
			pair.m_fFirstStopAt = 0;
			pair.m_fRifleAt = 0;
		}
	}

	protected float StepLength()
	{
		if (!m_AttackWaypoint)
			return 20;

		return m_AttackWaypoint.GetStepLength();
	}

	protected float PauseMs()
	{
		if (!m_AttackWaypoint)
			return 2000;

		return m_AttackWaypoint.GetPause() * 1000;
	}

	protected float LaneSpacing()
	{
		if (!m_AttackWaypoint)
			return 12;

		return m_AttackWaypoint.GetLaneOffset();
	}

	protected float Arrival()
	{
		if (!m_AttackWaypoint)
			return 8;

		return m_AttackWaypoint.GetArrivalRadius();
	}

	protected float CoverRadius()
	{
		if (!m_AttackWaypoint)
			return 5;

		return m_AttackWaypoint.GetCoverRadius();
	}

	// On the destination line, including a man out on his lane. The flat
	// radius treated that lane as short and the recall walked him onto
	// the point with everyone else. Well past the line is not a hold.
	protected bool ReachedDestination(vector origin)
	{
		if (FlatDistance(origin, m_vTarget) <= Arrival())
			return true;

		vector axis;
		vector right;
		if (!BuildAxis(axis, right))
			return false;

		float remaining = vector.Dot(m_vTarget - origin, axis);
		if (remaining > Arrival())
			return false;

		if (remaining < -Arrival())
			return false;

		return true;
	}

	protected float FlatDistance(vector a, vector b)
	{
		vector flatA = a;
		vector flatB = b;
		flatA[1] = 0;
		flatB[1] = 0;
		return vector.Distance(flatA, flatB);
	}

	protected void CancelAgent(AIAgent agent)
	{
		if (!agent || !m_Utility)
			return;

		SCR_AIMessage_Cancel message = SCR_AIMessage_Cancel.Create(this);
		message.SetReceiver(agent);
		m_Utility.m_Mailbox.RequestBroadcast(message, agent);
	}

	protected void ReleaseSoldiers()
	{
		m_mStanceAsk.Clear();
		m_mStanceAskAt.Clear();
		EndTreatment();

		for (int i = 0; i < m_mPairOf.Count(); i++)
		{
			AIAgent agent = m_mPairOf.GetKey(i);
			if (!agent)
				continue;

			KK_Passage.ReleasePass(agent);
			KK_PerceptionBoost.RestoreRecognition(agent, m_mPerceptionFactors);
			KK_GarrisonHold.SetAttackSearch(agent, false);
			KK_GarrisonHold.SetBoundSprint(agent, false);
			KK_GarrisonHold.SetRecalled(agent, false);
			KK_GarrisonHold.SetAdvancing(agent, false);
			KK_GarrisonHold.SetMoveFire(agent, false);
			IEntity body = agent.GetControlledEntity();
			if (body)
			{
				KK_GarrisonHold.SetPinned(body, false);
				KK_GarrisonHold.SetBarrelBackoff(body, false);
			}
			SetCrouch(agent, false);
			SetWeapon(agent, false);
			CancelLook(agent);
		}

		SendCancelMessagesToAllAgents();
		ReleaseAttackPassage();
		m_mCoverDetourAt.Clear();
		m_mCoverDetourCool.Clear();
		m_mCoverStillAt.Clear();
		m_mCoverPathWaitAt.Clear();
		m_mCoverPathWaitSpot.Clear();
		m_mHealCover.Clear();
		m_mHealCoverStillAt.Clear();
		m_mHealCoverOrder.Clear();
		m_mDynamicSpeed.Clear();
		m_mNearbyCover.Clear();
		m_mNearbyCoverAt.Clear();
		m_mNearbyCoverPos.Clear();
		m_BarrelStand.Clear();
		m_BarrelBackoff.Clear();
		m_mBarrelObstructAt.Clear();
		m_mBarrelBackoffs.Clear();
		m_mBarrelBackoffCool.Clear();
		KK_GarrisonHold.ReleaseOrderGroup(m_Group);
	}

	protected void SetWeapon(AIAgent agent, bool raised)
	{
		if (!agent)
			return;

		// Raising or lowering again restarts the pose and cuts off a climb.
		if (KK_AgentMove.CrossingObstacle(agent))
			return;

		IEntity body = agent.GetControlledEntity();
		if (!body)
			return;

		if (raised && (KK_GarrisonHold.HealHolding(agent) || KK_GarrisonHold.MedicDetail(agent)))
			return;

		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				body.FindComponent(CharacterControllerComponent)
			);

		if (!controller)
			return;

		// Repeating a lower restarts the pose and cuts the sprint.
		if (!raised && controller.IsWeaponADS())
			controller.SetWeaponADS(false);

		if (controller.IsWeaponRaised() != raised)
			controller.SetWeaponRaised(raised);

		// IsWeaponRaised stays true in low ready. The step wants the rifle
		// at high ready, and another raise is not what lifts that pose.
		if (raised && controller.IsPartiallyLowered())
			controller.SetPartialLower(false);
	}

	protected override void SendCancelMessagesToAllAgents()
	{
		if (m_Group && m_Utility)
		{
			array<AIAgent> agents = {};
			m_Group.GetAgents(agents);

			foreach (AIAgent agent : agents)
			{
				if (!agent)
					continue;

				CancelAgent(agent);
				KK_GarrisonHold.ReleaseFollowLocks(agent);
			}
		}

		KK_AgentMove.ReleaseHandlers(m_Group, m_mSoloHandlers);
	}

	void CancelAttack()
	{
		StopThoughts();

		if (m_bCancelled || m_bFinished)
			return;

		m_bCancelled = true;
		ReleaseSoldiers();

		if (SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: Attack activity cancelled");

		SCR_AIGroup group = m_Group;
		KK_AttackWaypoint waypoint = m_AttackWaypoint;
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

	protected void CompleteAttack()
	{
		StopThoughts();

		if (m_bFinished)
			return;

		m_bFinished = true;
		ReleaseSoldiers();

		if (SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: Attack completed");

		SCR_AIGroup group = m_Group;
		KK_AttackWaypoint waypoint = m_AttackWaypoint;
		Fail(true);

		if (group && waypoint)
			group.CompleteWaypoint(waypoint);
	}

	protected void AbortAttack(string reason)
	{
		if (m_bFinished)
			return;

		m_bFinished = true;
		ReleaseSoldiers();

		if (SCR_BaseGameMode.KK_LogEnabled())
			PrintFormat("KK: Attack aborted: %1", reason);

		SCR_AIGroup group = m_Group;
		KK_AttackWaypoint waypoint = m_AttackWaypoint;
		Fail(true);

		if (group && waypoint)
			group.CompleteWaypoint(waypoint);
	}

	void Supersede()
	{
		if (m_bCancelled || m_bFinished)
			return;

		m_bFinished = true;
		ReleaseSoldiers();
		SetActionState(EAIActionState.FAILED);
		SetRemoveAction(true);
	}

	bool IsLive()
	{
		if (m_bCancelled || m_bFinished || !m_AttackWaypoint)
			return false;

		EAIActionState state = GetActionState();
		return state != EAIActionState.FAILED &&
			state != EAIActionState.COMPLETED;
	}

	// The push leaves these men. A live contact puts them back on it.
	protected bool ServingTreatment(AIAgent agent)
	{
		return agent && m_Treatment.Contains(agent);
	}

	protected bool SquadContactOpen()
	{
		if (SquadInFight())
			return true;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (agent && KK_GarrisonHold.EngageContactOpen(agent))
					return true;
			}
		}

		return false;
	}

	protected bool NeedsTreatment(AIAgent agent)
	{
		if (!agent || !agent.GetControlledEntity())
			return false;

		if (!CanFight(agent) && !KK_GarrisonHold.IsDown(agent))
			return false;

		if (KK_GarrisonHold.IsDown(agent))
			return true;

		return KK_GarrisonHold.HealWarranted(agent);
	}

	// Fighters still on the push, all of them inside the finish distance.
	// A medic out with a patient does not count.
	protected bool FightersInside()
	{
		bool any = false;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!CanFight(agent) || ServingTreatment(agent))
					continue;

				if (!agent.GetControlledEntity())
					continue;

				if (!ReachedDestination(agent.GetControlledEntity().GetOrigin()))
					return false;

				any = true;
			}
		}

		return any;
	}

	// Every man who can walk is at the point, including a medic who has finished.
	protected bool WalkersInside()
	{
		bool any = false;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!CanFight(agent))
					continue;

				if (!agent.GetControlledEntity())
					continue;

				if (!ReachedDestination(agent.GetControlledEntity().GetOrigin()))
					return false;

				any = true;
			}
		}

		return any;
	}

	// Someone can still be helped. A downed man with nobody able to treat him does not hold the next order.
	protected bool TreatmentBlocksHandoff()
	{
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!NeedsTreatment(agent))
					continue;

				if (KK_GarrisonHold.IsDown(agent))
				{
					if (SomeoneCanTreat(agent))
						return true;

					continue;
				}

				if (KK_GarrisonHold.CanTreatPatient(agent, agent) || SomeoneCanTreat(agent))
					return true;
			}
		}

		return false;
	}

	protected bool SomeoneCanTreat(AIAgent patient)
	{
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent || agent == patient || !CanFight(agent))
					continue;

				if (KK_GarrisonHold.CanTreatPatient(agent, patient))
					return true;
			}
		}

		return false;
	}

	// An item is already in someone's hands. The push waits for that gesture.
	protected bool GestureInProgress()
	{
		if (m_Medic && KK_GarrisonHold.HealGesturePlaying(m_Medic))
			return true;

		foreach (AIAgent agent : m_Treatment)
		{
			if (agent && KK_GarrisonHold.HealGesturePlaying(agent))
				return true;
		}

		return false;
	}

	// A committed self-heal finishes before the attack hands off or ends.
	protected bool SquadHealBusy()
	{
		if (GestureInProgress())
			return true;

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!agent)
					continue;

				if (KK_GarrisonHold.HealHolding(agent))
					return true;
			}
		}

		return false;
	}

	// keepGesture leaves a medic, and the man he is treating, on an item
	// that is already in his hands. Everyone else goes back to the push.
	protected void EndTreatment(bool keepGesture = false)
	{
		bool medicBusy = keepGesture && GestureInProgress();
		array<AIAgent> release = {};
		foreach (AIAgent agent : m_Treatment)
		{
			if (!agent)
				continue;

			if (medicBusy && (agent == m_Medic || agent == m_MedicPatient))
				continue;

			if (keepGesture && KK_GarrisonHold.HealGesturePlaying(agent))
				continue;

			release.Insert(agent);
		}

		foreach (AIAgent agent : release)
		{
			ReleaseTreatmentHold(agent);
			m_Treatment.RemoveItem(agent);
		}

		if (m_Treatment.Count() > 0)
			return;

		m_Medic = null;
		m_MedicPatient = null;
		m_bMedicHeld = false;
	}

	// Pair a nearby helper with a man who cannot treat himself. The cover
	// run and the heal itself happen in DriveTreatment, including in a fight.
	protected void UpdateTreatment(float now)
	{
		array<AIAgent> patients = {};
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (NeedsMedicHelp(agent))
					patients.Insert(agent);
			}
		}

		bool medicBusy = GestureInProgress();
		AIAgent busyMedic = m_Medic;
		AIAgent busyPatient = m_MedicPatient;

		AIAgent patient = null;
		AIAgent medic = null;
		if (medicBusy && busyMedic && busyPatient)
		{
			patient = busyPatient;
			medic = busyMedic;
		}
		else if (PairStillValid(m_Medic, m_MedicPatient))
		{
			patient = m_MedicPatient;
			medic = m_Medic;
		}
		else
		{
			foreach (AIAgent candidate : patients)
			{
				AIAgent helper = PickMedic(candidate);
				if (!helper || !candidate.GetControlledEntity())
					continue;

				if (!patient)
				{
					patient = candidate;
					medic = helper;
					continue;
				}

				bool candidateDown = KK_GarrisonHold.IsDown(candidate);
				bool patientDown = KK_GarrisonHold.IsDown(patient);
				if (candidateDown && !patientDown)
				{
					patient = candidate;
					medic = helper;
					continue;
				}

				if (candidateDown != patientDown || !patient.GetControlledEntity())
					continue;

				float candidateAlong = FlatDistance(candidate.GetControlledEntity().GetOrigin(), m_vTarget);
				float patientAlong = FlatDistance(patient.GetControlledEntity().GetOrigin(), m_vTarget);
				if (candidateAlong > patientAlong)
				{
					patient = candidate;
					medic = helper;
				}
			}
		}

		if (!patient || !medic)
		{
			EndTreatment(true);
			return;
		}

		ref set<AIAgent> next = new set<AIAgent>();
		next.Insert(patient);
		next.Insert(medic);

		foreach (AIAgent agent : m_Treatment)
		{
			if (agent && !next.Contains(agent))
				ReleaseTreatmentHold(agent);
		}

		foreach (AIAgent agent : next)
		{
			if (m_Treatment.Contains(agent))
				continue;

			PullOffPush(agent);
			if (SCR_BaseGameMode.KK_LogEnabled())
			{
				string role = "held for treatment";
				if (agent == medic)
					role = "pulled off as medic";
				PrintFormat("KK: Attack %1 %2", SoldierName(agent), role);
			}
		}

		m_Treatment.Clear();
		foreach (AIAgent agent : next)
			m_Treatment.Insert(agent);

		KK_GarrisonHold.SetMedicDuty(medic, true);
		m_Medic = medic;
		m_MedicPatient = patient;
	}

	protected void DriveTreatment(float now)
	{
		foreach (AIAgent agent : m_Treatment)
		{
			if (!agent)
				continue;

			HoldTreatment(agent, MoverFor(agent), now);
		}
	}

	// Down, or hurt and unable to treat himself. A man who can bandage
	// himself stays on the self-heal path. A man still on his feet keeps
	// fighting until the wait after the hit has passed. A pair already
	// pulled stays pulled.
	protected bool NeedsMedicHelp(AIAgent agent)
	{
		if (!NeedsTreatment(agent))
			return false;

		if (KK_GarrisonHold.IsDown(agent))
			return true;

		if (KK_GarrisonHold.CanTreatPatient(agent, agent))
			return false;

		if (ServingTreatment(agent))
			return true;

		return KK_GarrisonHold.HealAfterHitReady(agent);
	}

	protected bool PairStillValid(AIAgent medic, AIAgent patient)
	{
		if (!medic || !patient || !CanFight(medic) || !NeedsMedicHelp(patient))
			return false;

		if (!medic.GetControlledEntity() || !patient.GetControlledEntity())
			return false;

		if (!KK_GarrisonHold.CanTreatPatient(medic, patient))
			return false;

		float apart = FlatDistance(
			medic.GetControlledEntity().GetOrigin(),
			patient.GetControlledEntity().GetOrigin()
		);
		if (apart <= MEDIC_NEAR_M)
			return true;

		return m_mHealCover.Contains(medic) || KK_GarrisonHold.HealHolding(medic);
	}

	// Cover run, wait for the partner, then the same heal actuators as
	// a self-heal. A close enemy still plants him to fight through.
	protected bool HoldTreatment(AIAgent agent, KK_AttackMover mover, float now)
	{
		if (!agent || !ServingTreatment(agent))
			return false;

		if (mover)
			mover.m_sFeet = TreatmentWhy(agent);

		// A medic finishes a self-heal gesture already playing, then treats
		// the patient. A drawn bandage for the patient stays on that job.
		if (agent == m_Medic)
		{
			if (
				KK_GarrisonHold.HealGesturePlaying(agent) &&
				!KK_GarrisonHold.TreatingOther(agent)
			)
				return HoldSelfHeal(agent, mover, now);
		}
		else if (HoldSelfHeal(agent, mover, now))
			return true;

		IEntity body = agent.GetControlledEntity();
		if (!body)
			return true;

		if (agent == m_MedicPatient && KK_GarrisonHold.IsDown(agent))
			return true;

		IEntity closeEnemy;
		vector closeAim;
		if (CanFight(agent) && KK_GarrisonHold.SpottedWithinAttackClose(body, closeEnemy, closeAim))
		{
			KK_GarrisonHold.SetMedicDetail(agent, false);
			KK_GarrisonHold.SetMedicHold(body, false);
			KK_GarrisonHold.SetCoverScramble(body, false);
			KK_GarrisonHold.SetBoundSprint(body, false);
			KK_GarrisonHold.LockSprintMove(body, false);
			KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
			KK_GarrisonHold.PlantForContact(body);
			ApplyWeaponForSpeed(agent, EMovementType.IDLE);
			KK_GarrisonHold.RaiseAfterSprint(agent);
			KK_GarrisonHold.PressPerceivedEnemy(agent);
			return true;
		}

		bool contact = TreatmentContact();
		if (contact)
			EnsurePairHealCover();
		else
		{
			ClearHealCover(m_Medic);
			ClearHealCover(m_MedicPatient);
		}

		if (!PairReadyToTreat())
		{
			if (contact && PairCoverHidden() && CanFight(agent))
			{
				if (AtHealCover(agent) && !PartnerAtHealCover(agent))
				{
					WaitAtHealCover(agent);
					return true;
				}

				HoldHealCover(agent, now);
				return true;
			}

			if (agent == m_Medic)
				CloseOnPatient(now);
			else
				HoldPatient(agent);

			return true;
		}

		BeginPairTreat();
		return true;
	}

	protected string TreatmentWhy(AIAgent agent)
	{
		if (!agent)
			return "treatment";

		if (agent == m_Medic && KK_GarrisonHold.TreatingOther(agent))
			return "treating partner";

		if (agent == m_MedicPatient && m_Medic && KK_GarrisonHold.TreatingOther(m_Medic))
			return "being treated";

		if (
			agent == m_Medic &&
			KK_GarrisonHold.HealGesturePlaying(agent) &&
			!KK_GarrisonHold.TreatingOther(agent)
		)
			return "healing";

		if (agent != m_Medic && KK_GarrisonHold.HealHolding(agent))
			return "healing";

		IEntity body = agent.GetControlledEntity();
		IEntity closeEnemy;
		vector closeAim;
		if (body && KK_GarrisonHold.SpottedWithinAttackClose(body, closeEnemy, closeAim))
			return "treatment, enemy close";

		if (PairReadyToTreat())
		{
			if (agent == m_Medic)
				return "treating partner";

			return "waiting to be treated";
		}

		if (TreatmentContact() && PairCoverHidden())
		{
			if (AtHealCover(agent) && !PartnerAtHealCover(agent))
				return "waiting at heal cover";

			if (m_mHealCover.Contains(agent))
				return "going to heal cover";

			return "looking for heal cover";
		}

		if (agent == m_Medic)
			return "closing on patient";

		return "waiting for medic";
	}

	protected bool TreatmentContact()
	{
		if (SquadContactOpen())
			return true;

		if (m_Medic && SoldierContact(m_Medic))
			return true;

		if (m_MedicPatient && SoldierContact(m_MedicPatient))
			return true;

		return false;
	}

	protected void EnsurePairHealCover()
	{
		if (!m_Medic || !m_MedicPatient)
			return;

		IEntity medicBody = m_Medic.GetControlledEntity();
		IEntity patientBody = m_MedicPatient.GetControlledEntity();
		if (!medicBody || !patientBody)
			return;

		vector spot;
		bool have = false;
		if (m_mHealCover.Contains(m_Medic))
		{
			spot = m_mHealCover.Get(m_Medic);
			have = true;
			if (
				!KK_GarrisonHold.IsDown(m_MedicPatient) &&
				m_mHealCover.Contains(m_MedicPatient) &&
				FlatDistance(spot, m_mHealCover.Get(m_MedicPatient)) > 0.5
			)
				have = false;
		}

		if (!have)
		{
			if (KK_GarrisonHold.IsDown(m_MedicPatient))
				spot = patientBody.GetOrigin();
			else if (HealSpotHidden(patientBody, patientBody.GetOrigin()))
				spot = patientBody.GetOrigin();
			else if (!PickHealCover(patientBody, spot) && !PickHealCover(medicBody, spot))
				spot = patientBody.GetOrigin();
		}

		m_mHealCover.Set(m_Medic, spot);
		if (!KK_GarrisonHold.IsDown(m_MedicPatient))
			m_mHealCover.Set(m_MedicPatient, spot);
	}

	protected bool PartnerAtHealCover(AIAgent agent)
	{
		AIAgent partner = HealPartner(agent);
		if (!partner)
			return false;

		if (KK_GarrisonHold.IsDown(partner))
			return true;

		return AtHealCover(partner);
	}

	protected AIAgent HealPartner(AIAgent agent)
	{
		if (agent == m_Medic)
			return m_MedicPatient;

		if (agent == m_MedicPatient)
			return m_Medic;

		return null;
	}

	protected bool PairCoverHidden()
	{
		if (!m_Medic || !m_MedicPatient || !m_mHealCover.Contains(m_Medic))
			return false;

		IEntity medicBody = m_Medic.GetControlledEntity();
		IEntity patientBody = m_MedicPatient.GetControlledEntity();
		if (!medicBody || !patientBody)
			return false;

		vector spot = m_mHealCover.Get(m_Medic);
		return HealSpotHidden(patientBody, spot) || HealSpotHidden(medicBody, spot);
	}

	protected bool PairReadyToTreat()
	{
		if (!m_Medic || !m_MedicPatient)
			return false;

		IEntity medicBody = m_Medic.GetControlledEntity();
		IEntity patientBody = m_MedicPatient.GetControlledEntity();
		if (!medicBody || !patientBody)
			return false;

		if (FlatDistance(medicBody.GetOrigin(), patientBody.GetOrigin()) > MEDIC_TREAT_M)
			return false;

		if (!TreatmentContact())
			return true;

		if (KK_GarrisonHold.IsDown(m_MedicPatient))
			return true;

		if (!PairCoverHidden())
			return true;

		return AtHealCover(m_Medic) && AtHealCover(m_MedicPatient);
	}

	protected void WaitAtHealCover(AIAgent agent)
	{
		if (!agent)
			return;

		IEntity body = agent.GetControlledEntity();
		if (!body)
			return;

		CancelAgent(agent);
		KK_AgentMove.SetWantedSpeed(agent, EMovementType.IDLE);
		KK_GarrisonHold.BrakeToZero(body);
		KK_GarrisonHold.SetCoverScramble(body, false);
		KK_GarrisonHold.SetCoverApproach(body, false);
		KK_GarrisonHold.SetCoverSnap(body, false);
		KK_GarrisonHold.SetBoundSprint(body, false);
		KK_GarrisonHold.LockSprintMove(body, false);
		KK_GarrisonHold.SetPinned(body, true);
		SetContactStance(agent, ECharacterStance.CROUCH);
	}

	protected void CloseOnPatient(float now)
	{
		if (!m_Medic || !m_MedicPatient)
			return;

		IEntity medicBody = m_Medic.GetControlledEntity();
		IEntity patientBody = m_MedicPatient.GetControlledEntity();
		if (!medicBody || !patientBody)
			return;

		if (SteerByPassage(m_Medic, EMovementType.RUN, now))
			return;

		m_bMedicHeld = false;
		KK_GarrisonHold.SetMedicHold(medicBody, false);
		KK_GarrisonHold.SetMedicDetail(m_Medic, false);
		KK_GarrisonHold.SetCoverApproach(medicBody, false);
		KK_GarrisonHold.SetCoverSnap(medicBody, false);
		KK_GarrisonHold.SetBoundSprint(m_Medic, false);

		// The close is a run. An aimed combat move would walk that step.
		KK_AgentMove.SetWantedSpeed(m_Medic, EMovementType.RUN);
		FreeAdvanceFeet(m_Medic);
		ApplyWeaponForSpeed(m_Medic, EMovementType.RUN);

		if (now - m_fMedicOrderAt < KK_AgentMove.REISSUE_INTERVAL_MS)
			return;

		KK_AgentMove.Issue(
			this,
			m_Group,
			m_Medic,
			patientBody.GetOrigin(),
			m_mSoloHandlers,
			KK_AgentMove.PRIORITY_LEVEL,
			EMovementType.RUN
		);
		m_fMedicOrderAt = now;
	}

	protected void BeginPairTreat()
	{
		if (!m_Medic || !m_MedicPatient)
			return;

		IEntity medicBody = m_Medic.GetControlledEntity();
		if (!medicBody)
			return;

		if (!m_bMedicHeld)
		{
			CancelAgent(m_Medic);
			m_bMedicHeld = true;
		}

		KK_GarrisonHold.SetMedicDetail(m_Medic, true);
		KK_GarrisonHold.SetMedicHold(medicBody, true);
		HoldPatient(m_MedicPatient);
		KK_GarrisonHold.HoldForHeal(m_Medic);
		KK_GarrisonHold.TryMedicTreat(m_Medic, m_MedicPatient);
	}

	protected AIAgent PickMedic(AIAgent patient)
	{
		if (!patient || !patient.GetControlledEntity())
			return null;

		AIAgent best;
		float bestDist = 0;
		vector origin = patient.GetControlledEntity().GetOrigin();

		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!CanFight(agent) || agent == patient || !agent.GetControlledEntity())
					continue;

				if (!KK_GarrisonHold.CanTreatPatient(agent, patient))
					continue;

				if (
					!KK_GarrisonHold.IsDown(patient) &&
					!KK_GarrisonHold.HealAfterHitReady(agent)
				)
					continue;

				float distance = FlatDistance(agent.GetControlledEntity().GetOrigin(), origin);
				if (distance > MEDIC_NEAR_M)
					continue;

				if (best && distance >= bestDist)
					continue;

				best = agent;
				bestDist = distance;
			}
		}

		return best;
	}

	protected void ReleaseTreatmentHold(AIAgent agent)
	{
		if (!agent)
			return;

		KK_GarrisonHold.SetMedicDetail(agent, false);
		KK_GarrisonHold.SetMedicDuty(agent, false);
		KK_GarrisonHold.SetMedicHold(agent, false);
		KK_GarrisonHold.ReleaseHealCommit(agent);
		KK_GarrisonHold.ReleaseHealHold(agent);
		ClearHealCover(agent);
		RestorePace(agent);
		KK_GarrisonHold.RaiseAfterSprint(agent);
	}

	protected void RestorePace(AIAgent agent)
	{
		if (!agent || KK_GarrisonHold.HealGesturePlaying(agent))
			return;

		KK_GarrisonHold.SetMedicHold(agent, false);
	}

	protected void HoldPatient(AIAgent patient)
	{
		if (!patient || KK_GarrisonHold.IsDown(patient))
			return;

		// The patient keeps his rifle and can still shoot. Only the medic
		// puts the weapon away for the bandage.
		KK_GarrisonHold.SetBoundSprint(patient, false);
		KK_GarrisonHold.SetMedicHold(patient, true);
	}

	protected void PullOffPush(AIAgent agent)
	{
		if (!agent)
			return;

		CancelAgent(agent);
		KK_GarrisonHold.SetBoundSprint(agent, false);
		IEntity body = agent.GetControlledEntity();
		if (body)
			KK_GarrisonHold.SetPinned(body, false);
	}

	// Men who finished treatment, or never left, and are still short of a hold.
	protected void RecallStragglers(float now)
	{
		foreach (KK_AttackPair pair : m_aPairs)
		{
			if (!pair)
				continue;

			foreach (AIAgent agent : pair.m_aAgents)
			{
				if (!CanFight(agent) || ServingTreatment(agent) || IsReleased(agent))
					continue;

				if (!agent.GetControlledEntity())
					continue;

				if (ReachedDestination(agent.GetControlledEntity().GetOrigin()))
					continue;

				if (HoldHealOrCover(agent, MoverFor(agent), now))
					continue;

				if (SteerByPassage(agent, EMovementType.RUN, now))
					continue;

				if (EngagePlantHolds(agent))
				{
					SlideAgentClock(m_mReturnAt, agent);
					continue;
				}

				if (
					m_mReturnAt.Contains(agent) &&
					now - m_mReturnAt.Get(agent) < KK_AgentMove.REISSUE_INTERVAL_MS
				)
					continue;

				KK_GarrisonHold.SetBoundSprint(agent, false);
				RestorePace(agent);
				KK_AgentMove.Issue(
					this,
					m_Group,
					agent,
					LaneDestination(pair, agent),
					m_mSoloHandlers,
					KK_AgentMove.PRIORITY_LEVEL,
					EMovementType.RUN
				);
				m_mReturnAt.Set(agent, now);
			}
		}
	}

	// Another order sits behind this one. The hold at the point is for
	// the last attack in the queue. A later waypoint has to be reached.
	protected bool HasFollowingWaypoint()
	{
		if (!m_Group || !m_AttackWaypoint)
			return false;

		array<AIWaypoint> waypoints = {};
		m_Group.GetWaypoints(waypoints);

		int index = waypoints.Find(m_AttackWaypoint);
		if (index < 0)
			return false;

		for (int i = index + 1; i < waypoints.Count(); i++)
		{
			if (waypoints[i])
				return true;
		}

		return false;
	}

	protected bool WaypointStillAssigned()
	{
		if (!m_Group || !m_AttackWaypoint)
			return false;

		array<AIWaypoint> waypoints = {};
		m_Group.GetWaypoints(waypoints);

		foreach (AIWaypoint waypoint : waypoints)
		{
			if (waypoint == m_AttackWaypoint)
				return true;
		}

		return false;
	}

	protected bool OrderWasReplaced()
	{
		return m_AttackWaypoint && m_AttackWaypoint.IsReplaced();
	}

	protected void RetainAfterRestart()
	{
		m_bRetain = true;
		SetActionState(EAIActionState.EVALUATED);
		SetRemoveAction(false);

		if (SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: Attack kept running after the group activity restarted");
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

		CancelAttack();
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

		CancelAttack();
	}

	override string GetActionDebugInfo()
	{
		return string.Format(
			"KK Attack: %1 pairs",
			m_aPairs.Count()
		);
	}
}
