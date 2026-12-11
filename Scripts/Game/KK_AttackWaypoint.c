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
	[Attribute("0", UIWidgets.ComboBox, "How the squad advances", "", ParamEnumArray.FromEnum(KK_EAttackPace))]
	protected KK_EAttackPace m_ePace;

	[Attribute("20", UIWidgets.EditBox, "Distance of one bound (m)")]
	protected float m_fStepLength;

	[Attribute("40", UIWidgets.EditBox, "How far a pair that is not engaging may get ahead of a pair that is (m).")]
	protected float m_fPairGap;

	[Attribute("2", UIWidgets.EditBox, "Seconds a pair waits after it stops engaging before it moves again. 0 moves immediately.")]
	protected float m_fPairResume;

	[Attribute("2", UIWidgets.EditBox, "Seconds to hold after a step. 0 goes straight on.")]
	protected float m_fPause;

	[Attribute("2", UIWidgets.EditBox, "Seconds after one fighter has stopped before the next pair bounds, if the others have not arrived. 0 waits for every fighter.")]
	protected float m_fCoverHandoff;

	[Attribute("12", UIWidgets.EditBox, "Distance between pair lanes (m)")]
	protected float m_fLaneOffset;

	[Attribute("8", UIWidgets.EditBox, "Distance to the point that finishes the order (m)")]
	protected float m_fArrivalRadius;

	[Attribute("12", UIWidgets.EditBox, "Seconds in one cover at the point before moving to the next. 0 stays.")]
	protected float m_fCoverRotate;

	[Attribute("25", UIWidgets.EditBox, "How far from the point he looks for cover (m).")]
	protected float m_fCoverRadius;

	[Attribute("6", UIWidgets.EditBox, "How far he must move from the cover he leaves when he rotates (m). 0 lets him pick the same spot.")]
	protected float m_fCoverRotateGap;

	[Attribute("0", UIWidgets.ComboBox, "Situation: in weak cover he looks for a better building or tall object nearby, including off to the side. The waypoint does not steer that choice. Destination: he takes that better spot only when it is closer to the waypoint. A better building behind him is ignored.", "", ParamEnumArray.FromEnum(KK_ECoverSeek))]
	protected KK_ECoverSeek m_eCoverSeek;

	[Attribute("0", UIWidgets.CheckBox, "On contact, free pairs fan out and step toward the known enemy, using cover. Engaging pairs stay and fight.")]
	protected bool m_bContactManeuver;

	[Attribute("18", UIWidgets.EditBox, "How far a contact maneuver spreads each pair from the push (m).")]
	protected float m_fContactFlank;

	[Attribute("40", UIWidgets.EditBox, "How far a contact maneuver may leave the push line (m).")]
	protected float m_fContactLeash;

	[Attribute("8", UIWidgets.EditBox, "Seconds a contact maneuver keeps the last place an enemy was known. 0 uses only a man he can see now.")]
	protected float m_fContactMemory;

	[Attribute("6", UIWidgets.EditBox, "How far apart contact cover must sit (m). 0 lets two men share a spot.")]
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
