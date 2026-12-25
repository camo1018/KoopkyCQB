class KK_DoorSearchStamp
{
	vector m_vOrigin;
	float m_fTime;
	vector m_vHeading;
	bool m_bHaveHeading;
	float m_fOpenAskedAt;
	IEntity m_AskedDoor;
	bool m_bCloseAsk;
}

class KK_DoorAssist
{
	protected static const float PASS_WIDTH = 0.5;
	protected static const float RAY_HEIGHT = 1.0;
	// Below this horizontal speed the last walk direction is kept.
	// A goal several floors away is not the corridor he is walking now.
	protected static const float MOVE_SPEED = 0.45;
	// UseDoorAction toggles. Ask again only after the leaf has stayed shut.
	protected static const float OPEN_RETRY_MS = 1200;

	protected static vector s_Unit;
	protected static vector s_Target;
	protected static BaseDoorComponent s_Door;
	protected static IEntity s_DoorEntity;
	protected static float s_BestDistance;
	protected static float s_Reach = 2;
	protected static bool s_bFromRay;

	protected static ref TraceParam s_Trace;
	protected static IEntity s_TraceUser;
	protected static ref map<AIAgent, ref KK_DoorSearchStamp> s_mStamps =
		new map<AIAgent, ref KK_DoorSearchStamp>();

	// True while a closed door ahead should pause the move clocks.
	// openedDoor remembers the door already asked to open.
	// The door in front of this soldier, without asking it to open.
	// Passage uses this to find the opening, then decides who may touch it.
	static IEntity FindBlockingDoor(
		notnull AIAgent agent,
		vector targetPosition)
	{
		IEntity user = agent.GetControlledEntity();
		BaseWorld world = GetGame().GetWorld();
		if (!user || !world)
			return null;

		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		s_Reach = 2;
		if (mode)
			s_Reach = mode.KK_GetDoorReach();

		s_Unit = user.GetOrigin();
		s_Target = WalkAim(agent, user, targetPosition);
		s_Door = null;
		s_DoorEntity = null;
		s_BestDistance = s_Reach + 1.0;
		s_bFromRay = false;

		if (!TraceDoor(world, user, false))
			return null;

		return s_DoorEntity;
	}

	static bool Handle(
		notnull AIAgent agent,
		vector targetPosition,
		out IEntity openedDoor)
	{
		if (!IsEnabled())
			return false;

		IEntity user = agent.GetControlledEntity();
		BaseWorld world = GetGame().GetWorld();
		if (!user || !world)
			return false;

		s_Unit = user.GetOrigin();
		s_Target = WalkAim(agent, user, targetPosition);
		float now = world.GetWorldTime();

		if (!DueForSearch(agent, s_Unit, now))
		{
			if (CloseAskDone(agent, openedDoor))
			{
				openedDoor = null;
				return false;
			}

			if (CloseAskPending(agent, openedDoor))
				return true;

			return KnownDoorStillBlocks(openedDoor);
		}

		RememberSearch(agent, s_Unit, now);
		s_Door = null;
		s_DoorEntity = null;
		s_BestDistance = s_Reach + 1.0;
		s_bFromRay = false;

		if (CloseAskDone(agent, openedDoor))
			openedDoor = null;

		if (!TraceDoor(world, user, true))
		{
			if (KnownDoorStillAhead(openedDoor))
				return true;

			openedDoor = null;
			return false;
		}

		// The leaf we closed is shut beside the path. Do not open it again
		// unless the walk ray hits it.
		if (ClosedByUs(agent) && !s_bFromRay)
		{
			openedDoor = null;
			return false;
		}

		bool closing = s_Door.IsOpen();
		if (!closing && s_Door.CanCharacterPass(PASS_WIDTH))
		{
			openedDoor = null;
			return false;
		}

		bool alreadyAsked = openedDoor == s_DoorEntity;
		if (ShouldAsk(agent, alreadyAsked, now, closing))
		{
			s_Door.UseDoorAction(user);
			RememberAsk(agent, s_DoorEntity, now, closing);
			openedDoor = s_DoorEntity;

			if (SCR_BaseGameMode.KK_LogEnabled())
			{
				if (closing)
					PrintFormat(
						"KK: Closing door %1 for %2",
						s_DoorEntity,
						agent
					);
				else
					PrintFormat(
						"KK: Opening door %1 for %2",
						s_DoorEntity,
						agent
					);
			}
		}
		else
		{
			openedDoor = s_DoorEntity;
		}

		return true;
	}

	protected static bool ShouldAsk(
		notnull AIAgent agent,
		bool alreadyAsked,
		float now,
		bool closing)
	{
		if (!s_Door || s_Door.IsOpening() || s_Door.IsClosing())
			return false;

		if (closing)
		{
			if (!s_Door.IsOpen())
				return false;
		}
		else
		{
			if (s_Door.GetNormalizedDoorState() > 0.05)
				return false;

			if (Math.AbsFloat(s_Door.GetControlValue()) > 0.2)
				return false;
		}

		if (!alreadyAsked)
			return true;

		KK_DoorSearchStamp stamp = s_mStamps.Get(agent);
		if (!stamp || stamp.m_AskedDoor != s_DoorEntity)
			return true;

		if (stamp.m_bCloseAsk != closing)
			return true;

		return now - stamp.m_fOpenAskedAt >= OPEN_RETRY_MS;
	}

	protected static void RememberAsk(
		notnull AIAgent agent,
		IEntity door,
		float now,
		bool closing)
	{
		KK_DoorSearchStamp stamp = s_mStamps.Get(agent);
		if (!stamp)
		{
			stamp = new KK_DoorSearchStamp();
			s_mStamps.Set(agent, stamp);
		}

		stamp.m_AskedDoor = door;
		stamp.m_fOpenAskedAt = now;
		stamp.m_bCloseAsk = closing;
	}

	protected static bool CloseAskPending(
		notnull AIAgent agent,
		IEntity openedDoor)
	{
		BaseDoorComponent door = CloseAskDoor(agent, openedDoor);
		return door && (door.IsOpen() || door.IsClosing());
	}

	protected static bool CloseAskDone(
		notnull AIAgent agent,
		IEntity openedDoor)
	{
		BaseDoorComponent door = CloseAskDoor(agent, openedDoor);
		return door && !door.IsOpen() && !door.IsClosing();
	}

	protected static BaseDoorComponent CloseAskDoor(
		notnull AIAgent agent,
		IEntity openedDoor)
	{
		if (!openedDoor)
			return null;

		KK_DoorSearchStamp stamp = s_mStamps.Get(agent);
		if (!stamp || !stamp.m_bCloseAsk || stamp.m_AskedDoor != openedDoor)
			return null;

		return FindDoor(openedDoor);
	}

	protected static bool ClosedByUs(notnull AIAgent agent)
	{
		KK_DoorSearchStamp stamp = s_mStamps.Get(agent);
		return stamp && stamp.m_bCloseAsk && s_Door && FindDoor(stamp.m_AskedDoor) == s_Door;
	}

	protected static bool IsEnabled()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return true;

		s_Reach = mode.KK_GetDoorReach();
		return mode.KK_GetOpenDoors();
	}

	protected static bool DueForSearch(
		notnull AIAgent agent,
		vector origin,
		float now)
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		float intervalMs = 200;
		float moveDistance = 0.4;

		if (mode)
		{
			intervalMs = mode.KK_GetDoorSearchInterval() * 1000.0;
			moveDistance = mode.KK_GetDoorSearchDistance();
			s_Reach = mode.KK_GetDoorReach();
		}

		KK_DoorSearchStamp stamp = s_mStamps.Get(agent);
		if (!stamp)
			return true;

		if (now - stamp.m_fTime >= intervalMs)
			return true;

		return vector.Distance(origin, stamp.m_vOrigin) >= moveDistance;
	}

	protected static void RememberSearch(
		notnull AIAgent agent,
		vector origin,
		float now)
	{
		KK_DoorSearchStamp stamp = s_mStamps.Get(agent);
		if (!stamp)
		{
			stamp = new KK_DoorSearchStamp();
			s_mStamps.Set(agent, stamp);
		}

		stamp.m_vOrigin = origin;
		stamp.m_fTime = now;
	}

	protected static bool KnownDoorStillBlocks(IEntity openedDoor)
	{
		if (!openedDoor)
			return false;

		BaseDoorComponent door = FindDoor(openedDoor);
		if (!door)
			return false;

		if (door.IsOpen() || door.CanCharacterPass(PASS_WIDTH))
			return false;

		return true;
	}

	// A later ray can miss the leaf and hit the frame. Keep the door already
	// found while it is still shut, in reach, and ahead of this move.
	protected static bool KnownDoorStillAhead(IEntity openedDoor)
	{
		if (!KnownDoorStillBlocks(openedDoor))
			return false;

		BaseDoorComponent door = FindDoor(openedDoor);
		if (!door)
			return false;

		vector pivot = door.GetDoorPivotPointWS();
		vector toDoor = pivot - s_Unit;
		toDoor[1] = 0;
		float distance = toDoor.Length();
		if (distance > s_Reach || distance < 0.05)
			return false;

		vector toTarget = s_Target - s_Unit;
		toTarget[1] = 0;
		if (toTarget.Length() < 0.05)
			return false;

		float ahead = vector.Dot(
			toDoor.Normalized(),
			toTarget.Normalized()
		);

		return ahead >= 0.15;
	}

	// The ray follows the way he is walking. While he is stopped, the last
	// direction is kept only when it still points at the goal.
	protected static vector WalkAim(
		notnull AIAgent agent,
		notnull IEntity user,
		vector goal)
	{
		vector origin = user.GetOrigin();
		vector flat = HorizontalVelocity(user);
		if (flat.Length() >= MOVE_SPEED)
		{
			flat.Normalize();
			StoreHeading(agent, flat);
			return origin + flat;
		}

		vector heading;
		if (!StoredHeading(agent, heading))
			return goal;

		// A new node is often off the last strafe. Aiming the door ray
		// down that old heading misses the doorway and the path never starts.
		vector toGoal = goal - origin;
		toGoal[1] = 0;
		if (toGoal.Length() > 0.5)
		{
			toGoal.Normalize();
			if (vector.Dot(heading, toGoal) < 0.5)
				return goal;
		}

		return origin + heading;
	}

	protected static vector HorizontalVelocity(notnull IEntity user)
	{
		Physics physics = user.GetPhysics();
		if (!physics)
			return vector.Zero;

		vector velocity = physics.GetVelocity();
		velocity[1] = 0;
		return velocity;
	}

	protected static void StoreHeading(
		notnull AIAgent agent,
		vector heading)
	{
		KK_DoorSearchStamp stamp = s_mStamps.Get(agent);
		if (!stamp)
		{
			stamp = new KK_DoorSearchStamp();
			s_mStamps.Set(agent, stamp);
		}

		stamp.m_vHeading = heading;
		stamp.m_bHaveHeading = true;
	}

	protected static bool StoredHeading(
		notnull AIAgent agent,
		out vector heading)
	{
		heading = vector.Zero;
		KK_DoorSearchStamp stamp = s_mStamps.Get(agent);
		if (!stamp || !stamp.m_bHaveHeading)
			return false;

		heading = stamp.m_vHeading;
		return heading.Length() > 0.5;
	}

	protected static bool TraceDoor(BaseWorld world, IEntity user, bool seeOpen)
	{
		vector toTarget = s_Target - s_Unit;
		toTarget[1] = 0;
		if (toTarget.Length() < 0.05)
			return false;

		toTarget.Normalize();
		vector start = s_Unit + Vector(0, RAY_HEIGHT, 0);

		if (!s_Trace)
			s_Trace = new TraceParam();

		s_TraceUser = user;
		s_Trace.Flags = TraceFlags.ENTS | TraceFlags.WORLD;
		s_Trace.Exclude = user;
		s_Trace.Start = start;
		s_Trace.End = start + (toTarget * s_Reach);

		float result = world.TraceMove(s_Trace, FilterDoorTrace);
		s_TraceUser = null;
		if (result >= 0.98)
			return false;

		// An open leaf on the ray is blocking the walk. Its hinge can sit
		// off to the side, so the closed-door hinge checks do not apply.
		if (seeOpen)
		{
			BaseDoorComponent openDoor = FindDoor(s_Trace.TraceEnt);
			if (openDoor && openDoor.IsOpen())
			{
				s_Door = openDoor;
				s_DoorEntity = s_Trace.TraceEnt;
				s_bFromRay = true;
				return true;
			}
		}

		ConsiderDoor(s_Trace.TraceEnt);
		if (s_Door)
			s_bFromRay = true;

		if (!s_Door)
		{
			vector hit = start + ((s_Trace.End - start) * result);
			ConsiderDoorsNear(world, hit);
		}

		return s_Door != null;
	}

	// The first hit is often the frame beside the leaf. Look a short way
	// around that hit for the door itself.
	protected static void ConsiderDoorsNear(BaseWorld world, vector hit)
	{
		if (!world)
			return;

		world.QueryEntitiesBySphere(
			hit,
			0.9,
			OnNearbyDoor,
			null,
			EQueryEntitiesFlags.STATIC |
			EQueryEntitiesFlags.DYNAMIC |
			EQueryEntitiesFlags.WITH_OBJECT
		);
	}

	protected static bool OnNearbyDoor(IEntity entity)
	{
		ConsiderDoor(entity);
		return true;
	}

	protected static bool FilterDoorTrace(
		IEntity entity,
		vector start = "0 0 0",
		vector dir = "0 0 0")
	{
		IEntity current = entity;
		int depth;

		while (current && depth < 8)
		{
			if (current == s_TraceUser)
				return false;

			if (ChimeraCharacter.Cast(current))
				return false;

			current = current.GetParent();
			depth++;
		}

		return true;
	}

	protected static void ConsiderDoor(IEntity entity)
	{
		BaseDoorComponent door = FindDoor(entity);
		if (!door)
			return;

		if (door.IsOpen() || door.CanCharacterPass(PASS_WIDTH))
			return;

		vector pivot = door.GetDoorPivotPointWS();
		vector toDoor = pivot - s_Unit;
		toDoor[1] = 0;
		float distance = toDoor.Length();

		if (distance > s_Reach || distance < 0.05)
			return;

		vector toTarget = s_Target - s_Unit;
		toTarget[1] = 0;
		if (toTarget.Length() < 0.05)
			return;

		float ahead = vector.Dot(
			toDoor.Normalized(),
			toTarget.Normalized()
		);

		if (ahead < 0.15)
			return;

		if (s_Door && distance >= s_BestDistance)
			return;

		s_Door = door;
		s_DoorEntity = entity;
		s_BestDistance = distance;
	}

	protected static BaseDoorComponent FindDoor(IEntity entity)
	{
		IEntity current = entity;
		int depth;

		while (current && depth < 4)
		{
			BaseDoorComponent door = BaseDoorComponent.Cast(
				current.FindComponent(BaseDoorComponent)
			);

			if (door)
				return door;

			current = current.GetParent();
			depth++;
		}

		return null;
	}
}
