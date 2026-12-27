enum KK_EAttackPace
{
	ADVANCE,
	BOUND,
	TAKE_COVER
}

enum KK_ECoverSeek
{
	SITUATION,
	DESTINATION
}

class KK_AttackWaypointClass : SCR_AIWaypointClass
{
}

class KK_AttackWaypoint : SCR_AIWaypoint
{
	[Attribute("0", UIWidgets.ComboBox, "Attack pace", "", ParamEnumArray.FromEnum(KK_EAttackPace))]
	protected KK_EAttackPace m_ePace;

	[Attribute("20", UIWidgets.EditBox, "Attack step length (m)")]
	protected float m_fStepLength;

	[Attribute("40", UIWidgets.EditBox, "Attack pair gap (m)")]
	protected float m_fPairGap;

	[Attribute("2", UIWidgets.EditBox, "Attack pair resume (s). 0 moves as soon as the fight ends.")]
	protected float m_fPairResume;

	[Attribute("2", UIWidgets.EditBox, "Attack pause (s). 0 goes straight on.")]
	protected float m_fPause;

	[Attribute("2", UIWidgets.EditBox, "Cover handoff (s). 0 waits until every fighter who can still fight has arrived.")]
	protected float m_fCoverHandoff;

	[Attribute("12", UIWidgets.EditBox, "Attack lane spacing (m)")]
	protected float m_fLaneOffset;

	[Attribute("8", UIWidgets.EditBox, "Attack finish distance (m)")]
	protected float m_fArrivalRadius;

	[Attribute("12", UIWidgets.EditBox, "Cover rotate (s). 0 stays in the first cover.")]
	protected float m_fCoverRotate;

	[Attribute("25", UIWidgets.EditBox, "Cover radius (m)")]
	protected float m_fCoverRadius;

	[Attribute("6", UIWidgets.EditBox, "Cover rotate gap (m). 0 lets him pick the same spot again.")]
	protected float m_fCoverRotateGap;

	[Attribute("0", UIWidgets.ComboBox, "Prefer cover toward the waypoint. Situation takes the nearest better cover. Destination takes a better spot only when it is closer to the waypoint.", "", ParamEnumArray.FromEnum(KK_ECoverSeek))]
	protected KK_ECoverSeek m_eCoverSeek;

	[Attribute("0", UIWidgets.CheckBox, "Attack contact maneuver")]
	protected bool m_bContactManeuver;

	[Attribute("18", UIWidgets.EditBox, "Attack contact flank (m)")]
	protected float m_fContactFlank;

	[Attribute("40", UIWidgets.EditBox, "Attack contact leash (m)")]
	protected float m_fContactLeash;

	[Attribute("8", UIWidgets.EditBox, "Attack contact memory (s). 0 uses only a man someone can see now.")]
	protected float m_fContactMemory;

	[Attribute("6", UIWidgets.EditBox, "Attack contact spread (m). 0 lets two soldiers share a spot.")]
	protected float m_fContactSpread;

	protected bool m_bReplaced;

	KK_EAttackPace GetPace()
	{
		if (m_ePace == KK_EAttackPace.BOUND)
			return KK_EAttackPace.BOUND;

		if (m_ePace == KK_EAttackPace.TAKE_COVER)
			return KK_EAttackPace.TAKE_COVER;

		return KK_EAttackPace.ADVANCE;
	}

	void SetPace(KK_EAttackPace pace)
	{
		if (pace != KK_EAttackPace.BOUND && pace != KK_EAttackPace.TAKE_COVER)
			pace = KK_EAttackPace.ADVANCE;

		m_ePace = pace;
	}

	float GetStepLength()
	{
		return Math.Max(m_fStepLength, 8);
	}

	float GetPairGap()
	{
		return Math.Max(m_fPairGap, 8);
	}

	float GetPairResume()
	{
		return Math.Max(m_fPairResume, 0);
	}

	float GetPause()
	{
		return Math.Max(m_fPause, 0);
	}

	float GetCoverHandoff()
	{
		return Math.Max(m_fCoverHandoff, 0);
	}

	float GetLaneOffset()
	{
		return Math.Max(m_fLaneOffset, 4);
	}

	float GetArrivalRadius()
	{
		return Math.Max(m_fArrivalRadius, 3);
	}

	float GetCoverRotate()
	{
		return Math.Max(m_fCoverRotate, 0);
	}

	float GetCoverRadius()
	{
		return Math.Max(m_fCoverRadius, 5);
	}

	float GetCoverRotateGap()
	{
		return Math.Max(m_fCoverRotateGap, 0);
	}

	KK_ECoverSeek GetCoverSeek()
	{
		if (m_eCoverSeek == KK_ECoverSeek.DESTINATION)
			return KK_ECoverSeek.DESTINATION;

		return KK_ECoverSeek.SITUATION;
	}

	bool GetContactManeuver()
	{
		return m_bContactManeuver;
	}

	float GetContactFlank()
	{
		return Math.Max(m_fContactFlank, 4);
	}

	float GetContactLeash()
	{
		return Math.Max(m_fContactLeash, 8);
	}

	float GetContactMemory()
	{
		return Math.Max(m_fContactMemory, 0);
	}

	float GetContactSpread()
	{
		return Math.Max(m_fContactSpread, 0);
	}

	void ApplyScenarioSettings()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return;

		m_fStepLength = mode.KK_GetAttackStepLength();
		m_fPairGap = mode.KK_GetAttackPairGap();
		m_fPairResume = mode.KK_GetAttackPairResume();
		m_fPause = mode.KK_GetAttackPause();
		m_fCoverHandoff = mode.KK_GetCoverHandoff();
		m_fLaneOffset = mode.KK_GetAttackLaneOffset();
		m_fArrivalRadius = mode.KK_GetAttackArrivalRadius();
		m_fCoverRotate = mode.KK_GetCoverRotate();
		m_fCoverRadius = mode.KK_GetCoverRadius();
		m_fCoverRotateGap = mode.KK_GetCoverRotateGap();
		m_eCoverSeek = mode.KK_GetCoverSeek();
		m_bContactManeuver = mode.KK_GetAttackContactManeuver();
		m_fContactFlank = mode.KK_GetAttackContactFlank();
		m_fContactLeash = mode.KK_GetAttackContactLeash();
		m_fContactMemory = mode.KK_GetAttackContactMemory();
		m_fContactSpread = mode.KK_GetAttackContactSpread();
	}

	void MarkReplaced()
	{
		m_bReplaced = true;
	}

	bool IsReplaced()
	{
		return m_bReplaced;
	}

	override SCR_AIWaypointState CreateWaypointState(
		SCR_AIGroupUtilityComponent groupUtilityComp)
	{
		return new KK_AttackWaypointState(
			groupUtilityComp,
			this
		);
	}
}
