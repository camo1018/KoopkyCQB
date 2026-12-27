class KK_ClearBuildingWaypointClass : SCR_AIWaypointClass
{
}

class KK_ClearBuildingWaypoint : SCR_AIWaypoint
{
	[Attribute("75", UIWidgets.EditBox, "Clear building search radius (m)")]
	protected float m_fBuildingSearchRadius;

	[Attribute("2.5", UIWidgets.EditBox, "Horizontal sample spacing (m)")]
	protected float m_fHorizontalSpacing;
	
	[Attribute("1.0", UIWidgets.EditBox, "Vertical sample spacing (m)")]
	protected float m_fVerticalSpacing;

	[Attribute("1.25", UIWidgets.EditBox, "Merge nearby points (m)")]
	protected float m_fDeduplicateDistance;

	[Attribute("4", UIWidgets.EditBox, "Room size (m)")]
	protected float m_fClusterRadius;

	[Attribute("3", UIWidgets.ComboBox, "Clear squad split", "", ParamEnumArray.FromEnum(KK_EClearSpareMode))]
	protected KK_EClearSpareMode m_eSpareMode;

	[Attribute("1", UIWidgets.EditBox, "Clear visited distance (m)")]
	protected float m_fArrivalRadius;

	[Attribute("45", UIWidgets.EditBox, "Clear movement timeout (s)")]
	protected float m_fMovementTimeout;

	[Attribute("3", UIWidgets.EditBox, "Clear no-progress timeout (s)")]
	protected float m_fStuckTimeout;

	[Attribute("1", UIWidgets.EditBox, "Clear retries")]
	protected int m_iMaximumRetries;

	[Attribute("1", UIWidgets.EditBox, "Clear defer retries")]
	protected int m_iDeferRetries;

	[Attribute("1", UIWidgets.CheckBox, "Clear fails the rest of the room")]
	protected bool m_bFailClusterOnUnreachable = true;

	[Attribute("0", UIWidgets.CheckBox, "Draw interior points")]
	protected bool m_bDebugDraw;

	protected BaseBuilding m_OrderBuilding;
	protected bool m_bOrderBuildingLocked;
	protected bool m_bReplaced;
	protected vector m_vOrderAim;
	protected bool m_bHasOrderAim;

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

	int GetSpareMode()
	{
		if (m_eSpareMode < 0 || m_eSpareMode > KK_EClearSpareMode.SPREAD_PAIRS)
			return KK_EClearSpareMode.FREE_PAIRS;

		return m_eSpareMode;
	}

	float GetArrivalRadius()
	{
		return m_fArrivalRadius;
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

	int GetDeferRetries()
	{
		return Math.Max(m_iDeferRetries, 0);
	}

	bool GetFailClusterOnUnreachable()
	{
		return m_bFailClusterOnUnreachable;
	}

	void SetOrderBuilding(BaseBuilding building, bool locked)
	{
		m_OrderBuilding = building;
		m_bOrderBuildingLocked = locked && building;
	}

	void SetOrderAim(vector aim)
	{
		m_vOrderAim = aim;
		m_bHasOrderAim = true;
	}

	bool HasOrderAim()
	{
		return m_bHasOrderAim;
	}

	vector GetOrderAim()
	{
		return m_vOrderAim;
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

		m_fBuildingSearchRadius = mode.KK_GetClearSearchRadius();
		m_fHorizontalSpacing = mode.KK_GetHorizontalSpacing();
		m_fVerticalSpacing = mode.KK_GetVerticalSpacing();
		m_fDeduplicateDistance = mode.KK_GetDeduplicateDistance();
		m_fClusterRadius = mode.KK_GetClusterRadius();
		m_eSpareMode = mode.KK_GetClearSpareMode();
		m_fArrivalRadius = mode.KK_GetClearArrivalRadius();
		m_fMovementTimeout = mode.KK_GetClearMovementTimeout();
		m_fStuckTimeout = mode.KK_GetClearStuckTimeout();
		m_iMaximumRetries = mode.KK_GetClearMaximumRetries();
		m_iDeferRetries = mode.KK_GetClearDeferRetries();
		m_bFailClusterOnUnreachable = mode.KK_GetClearFailCluster();
	}

	override SCR_AIWaypointState CreateWaypointState(
		SCR_AIGroupUtilityComponent groupUtilityComp)
	{
		return new KK_ClearBuildingWaypointState(
			groupUtilityComp,
			this
		);
	}
}