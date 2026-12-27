class KK_GarrisonBuildingWaypointClass : SCR_AIWaypointClass
{
}

class KK_GarrisonBuildingWaypoint : SCR_AIWaypoint
{
	[Attribute("75", UIWidgets.EditBox, "Garrison building search radius (m)")]
	protected float m_fBuildingSearchRadius;

	[Attribute("2.5", UIWidgets.EditBox, "Horizontal sample spacing (m)")]
	protected float m_fHorizontalSpacing;

	[Attribute("1.0", UIWidgets.EditBox, "Vertical sample spacing (m)")]
	protected float m_fVerticalSpacing;

	[Attribute("1.25", UIWidgets.EditBox, "Merge nearby points (m)")]
	protected float m_fDeduplicateDistance;

	[Attribute("4", UIWidgets.EditBox, "Room size (m)")]
	protected float m_fClusterRadius;

	[Attribute("2.5", UIWidgets.EditBox, "Garrison arrival distance (m)")]
	protected float m_fArrivalRadius;

	[Attribute("5", UIWidgets.EditBox, "Garrison hold radius (m)")]
	protected float m_fHoldRadius;

	[Attribute("1", UIWidgets.EditBox, "Placed waypoint hold radius (m)")]
	protected float m_fAuthoredHoldRadius;

	[Attribute("3", UIWidgets.EditBox, "Garrison pull-back interval (s)")]
	protected float m_fReassignmentInterval;

	[Attribute("20", UIWidgets.EditBox, "Garrison rotate minimum (s)")]
	protected float m_fRotateIntervalMin;

	[Attribute("60", UIWidgets.EditBox, "Garrison rotate maximum (s)")]
	protected float m_fRotateIntervalMax;

	[Attribute("1", UIWidgets.CheckBox, "Rotate during combat")]
	protected bool m_bRotateDuringCombat = true;

	[Attribute("45", UIWidgets.EditBox, "Garrison movement timeout (s)")]
	protected float m_fMovementTimeout;

	[Attribute("3", UIWidgets.EditBox, "Garrison no-progress timeout (s)")]
	protected float m_fStuckTimeout;

	[Attribute("1", UIWidgets.EditBox, "Garrison retries")]
	protected int m_iMaximumRetries;

	[Attribute("1", UIWidgets.CheckBox, "Garrison fails the rest of the room")]
	protected bool m_bFailClusterOnUnreachable = true;

	[Attribute("0", UIWidgets.CheckBox, "Hold doors and windows")]
	protected bool m_bClassifyOpenings;

	[Attribute("0", UIWidgets.CheckBox, "Draw interior points")]
	protected bool m_bDebugDraw;

	protected BaseBuilding m_OrderBuilding;
	protected bool m_bOrderBuildingLocked;
	protected bool m_bReplaced;

	float GetBuildingSearchRadius()
	{
		return m_fBuildingSearchRadius;
	}

	float GetHorizontalSpacing()
	{
		return Math.Max(
			m_fHorizontalSpacing,
			1.5
		);
	}

	float GetVerticalSpacing()
	{
		return Math.Max(
			m_fVerticalSpacing,
			1.0
		);
	}

	float GetDeduplicateDistance()
	{
		return m_fDeduplicateDistance;
	}

	float GetClusterRadius()
	{
		return m_fClusterRadius;
	}

	float GetArrivalRadius()
	{
		return m_fArrivalRadius;
	}

	float GetHoldRadius()
	{
		return Math.Max(
			m_fHoldRadius,
			GetArrivalRadius()
		);
	}

	float GetAuthoredHoldRadius()
	{
		return Math.Max(m_fAuthoredHoldRadius, 0.25);
	}

	float GetReassignmentInterval()
	{
		return Math.Max(
			m_fReassignmentInterval,
			1.0
		);
	}

	float GetRotateIntervalMin()
	{
		return Math.Max(m_fRotateIntervalMin, 1.0);
	}

	float GetRotateIntervalMax()
	{
		return Math.Max(m_fRotateIntervalMax, GetRotateIntervalMin());
	}

	bool GetRotateDuringCombat()
	{
		return m_bRotateDuringCombat;
	}

	float GetMovementTimeout()
	{
		return m_fMovementTimeout;
	}

	float GetStuckTimeout()
	{
		return m_fStuckTimeout;
	}

	int GetMaximumRetries()
	{
		return m_iMaximumRetries;
	}

	bool GetFailClusterOnUnreachable()
	{
		return m_bFailClusterOnUnreachable;
	}

	bool GetClassifyOpenings()
	{
		return m_bClassifyOpenings;
	}

	void SetOrderBuilding(BaseBuilding building, bool locked)
	{
		m_OrderBuilding = building;
		m_bOrderBuildingLocked = locked && building;
	}

	BaseBuilding GetOrderBuilding()
	{
		return m_OrderBuilding;
	}

	bool IsOrderBuildingLocked()
	{
		return m_bOrderBuildingLocked && m_OrderBuilding;
	}

	void MarkReplaced()
	{
		m_bReplaced = true;
	}

	bool IsReplaced()
	{
		return m_bReplaced;
	}

	bool GetDebugDraw()
	{
		if (m_bDebugDraw)
			return true;

		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return false;

		return mode.KK_GetDebugDraw();
	}

	void ApplyScenarioSettings()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return;

		m_fBuildingSearchRadius = mode.KK_GetGarrisonSearchRadius();
		m_fHorizontalSpacing = mode.KK_GetHorizontalSpacing();
		m_fVerticalSpacing = mode.KK_GetVerticalSpacing();
		m_fDeduplicateDistance = mode.KK_GetDeduplicateDistance();
		m_fClusterRadius = mode.KK_GetClusterRadius();
		m_fArrivalRadius = mode.KK_GetGarrisonArrivalRadius();
		m_fHoldRadius = mode.KK_GetHoldRadius();
		m_fAuthoredHoldRadius = mode.KK_GetAuthoredHoldRadius();
		m_fReassignmentInterval = mode.KK_GetReassignmentInterval();
		m_fRotateIntervalMin = mode.KK_GetRotateIntervalMin();
		m_fRotateIntervalMax = mode.KK_GetRotateIntervalMax();
		m_bRotateDuringCombat = mode.KK_GetRotateDuringCombat();
		m_fMovementTimeout = mode.KK_GetGarrisonMovementTimeout();
		m_fStuckTimeout = mode.KK_GetGarrisonStuckTimeout();
		m_iMaximumRetries = mode.KK_GetGarrisonMaximumRetries();
		m_bFailClusterOnUnreachable = mode.KK_GetGarrisonFailCluster();
		m_bClassifyOpenings = mode.KK_GetClassifyOpenings();
	}

	override SCR_AIWaypointState CreateWaypointState(
		SCR_AIGroupUtilityComponent groupUtilityComp)
	{
		return new KK_GarrisonBuildingWaypointState(
			groupUtilityComp,
			this
		);
	}
}
