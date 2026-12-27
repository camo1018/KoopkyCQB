enum KK_EAttackDebug
{
	OFF,
	BASIC,
	VERBOSE
}

enum KK_EClearSpareMode
{
	STACK,
	PREVIOUS_ROOM,
	STAGE_NEXT,
	FREE_PAIRS,
	SPREAD,
	SPREAD_PAIRS
}

enum KK_ENavMode
{
	OFF,
	MAKE_WAY,
	PASS_THROUGH
}

enum KK_EAimMode
{
	CHEST_THEN_HEAD,
	HEAD_THEN_CHEST,
	CHEST,
	HEAD,
	RANDOM
}

modded class SCR_BaseGameMode
{
	[Attribute("2.5", UIWidgets.EditBox, "Horizontal sample spacing (m)", category: "Koopky CQB/Interior")]
	protected float m_fKK_HorizontalSpacing;

	[Attribute("1.0", UIWidgets.EditBox, "Vertical sample spacing (m)", category: "Koopky CQB/Interior")]
	protected float m_fKK_VerticalSpacing;

	[Attribute("1.25", UIWidgets.EditBox, "Merge nearby points (m)", category: "Koopky CQB/Interior")]
	protected float m_fKK_DeduplicateDistance;

	[Attribute("4", UIWidgets.EditBox, "Room size (m)", category: "Koopky CQB/Interior")]
	protected float m_fKK_ClusterRadius;

	[Attribute("0", UIWidgets.CheckBox, "Drop floors that are not walk-connected", category: "Koopky CQB/Interior")]
	protected bool m_bKK_FilterUnreachableIslands;

	[Attribute("1", UIWidgets.CheckBox, "Drop points on open ground. Floors, balconies, and roofs stay.", category: "Koopky CQB/Interior")]
	protected bool m_bKK_FilterBuildingSurfaces;

	[Attribute("1", UIWidgets.CheckBox, "Garrison after the last clear", category: "Koopky CQB/Clear")]
	protected bool m_bKK_GarrisonAfterClear;

	[Attribute("1", UIWidgets.CheckBox, "Start from the order. A player squad starts on the floor and side where the order was placed.", category: "Koopky CQB/Clear")]
	protected bool m_bKK_StartFromOrder;

	[Attribute("3", UIWidgets.ComboBox, "Clear squad split", "", ParamEnumArray.FromEnum(KK_EClearSpareMode), category: "Koopky CQB/Clear")]
	protected KK_EClearSpareMode m_eKK_ClearSpareMode;

	[Attribute("75", UIWidgets.EditBox, "Clear building search radius (m)", category: "Koopky CQB/Clear")]
	protected float m_fKK_ClearSearchRadius;

	[Attribute("1", UIWidgets.EditBox, "Clear visited distance (m)", category: "Koopky CQB/Clear")]
	protected float m_fKK_ClearArrivalRadius;

	[Attribute("8", UIWidgets.EditBox, "Clear seen distance (m)", category: "Koopky CQB/Clear")]
	protected float m_fKK_SightVisitRange;

	[Attribute("0.5", UIWidgets.EditBox, "Clear sight height (m)", category: "Koopky CQB/Clear")]
	protected float m_fKK_SightAimHeight;

	[Attribute("0.25", UIWidgets.EditBox, "Clear seen retry (s)", category: "Koopky CQB/Clear")]
	protected float m_fKK_SightRetry;

	[Attribute("1", UIWidgets.CheckBox, "Stop once the point is seen", category: "Koopky CQB/Clear")]
	protected bool m_bKK_StopWhenSeen;

	[Attribute("45", UIWidgets.EditBox, "Clear movement timeout (s)", category: "Koopky CQB/Clear")]
	protected float m_fKK_ClearMovementTimeout;

	[Attribute("3", UIWidgets.EditBox, "Clear no-progress timeout (s)", category: "Koopky CQB/Clear")]
	protected float m_fKK_ClearStuckTimeout;

	[Attribute("1", UIWidgets.EditBox, "Clear retries", category: "Koopky CQB/Clear")]
	protected int m_iKK_ClearMaximumRetries;

	[Attribute("1", UIWidgets.EditBox, "Clear defer retries", category: "Koopky CQB/Clear")]
	protected int m_iKK_ClearDeferRetries;

	[Attribute("1", UIWidgets.CheckBox, "Clear fails the rest of the room", category: "Koopky CQB/Clear")]
	protected bool m_bKK_ClearFailCluster;

	[Attribute("75", UIWidgets.EditBox, "Garrison building search radius (m)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_GarrisonSearchRadius;

	[Attribute("2.5", UIWidgets.EditBox, "Garrison arrival distance (m)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_GarrisonArrivalRadius;

	[Attribute("5", UIWidgets.EditBox, "Garrison hold radius (m)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_HoldRadius;

	[Attribute("1", UIWidgets.EditBox, "Placed waypoint hold radius (m)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_AuthoredHoldRadius;

	[Attribute("3", UIWidgets.EditBox, "Garrison pull-back interval (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_ReassignmentInterval;

	[Attribute("20", UIWidgets.EditBox, "Garrison rotate minimum (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_RotateIntervalMin;

	[Attribute("60", UIWidgets.EditBox, "Garrison rotate maximum (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_RotateIntervalMax;

	[Attribute("1", UIWidgets.CheckBox, "Rotate during combat", category: "Koopky CQB/Garrison")]
	protected bool m_bKK_RotateDuringCombat;

	[Attribute("45", UIWidgets.EditBox, "Garrison movement timeout (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_GarrisonMovementTimeout;

	[Attribute("3", UIWidgets.EditBox, "Garrison no-progress timeout (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_GarrisonStuckTimeout;

	[Attribute("1", UIWidgets.EditBox, "Garrison retries", category: "Koopky CQB/Garrison")]
	protected int m_iKK_GarrisonMaximumRetries;

	[Attribute("1", UIWidgets.CheckBox, "Garrison fails the rest of the room", category: "Koopky CQB/Garrison")]
	protected bool m_bKK_GarrisonFailCluster;

	[Attribute("0", UIWidgets.CheckBox, "Hold doors and windows", category: "Koopky CQB/Garrison")]
	protected bool m_bKK_ClassifyOpenings;

	[Attribute("12", UIWidgets.EditBox, "Attack lane spacing (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackLaneOffset;

	[Attribute("20", UIWidgets.EditBox, "Attack step length (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackStepLength;

	[Attribute("40", UIWidgets.EditBox, "Attack pair gap (m). A value shorter than one step is raised to one step so a bound can finish.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackPairGap;

	[Attribute("2", UIWidgets.EditBox, "Attack pair resume (s). 0 moves as soon as the fight ends.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackPairResume;

	[Attribute("2", UIWidgets.EditBox, "Attack pause (s). 0 goes straight on.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackPause;

	[Attribute("2", UIWidgets.EditBox, "Cover handoff (s). 0 waits until every fighter who can still fight has arrived.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverHandoff;

	[Attribute("1", UIWidgets.CheckBox, "Attack engage. Soldiers aim and fire at a man perception has noticed, without waiting to confirm him.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngage;

	[Attribute("1", UIWidgets.CheckBox, "Attack medic. A nearby man leaves the push to treat a teammate who is down or cannot treat himself.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackMedic;

	[Attribute("0", UIWidgets.CheckBox, "Disable collision. On an attack, a soldier keeps collision until someone is blocking him, then ignores character collision until he has walked clear.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackDisableCollision;

	[Attribute("0", UIWidgets.ComboBox, "Attack debug. Off draws nothing. Basic shows pace, pair, and why the soldier is moving or holding. Verbose adds step distance, speed, stand time, and post-fight locks.", "", ParamEnumArray.FromEnum(KK_EAttackDebug), category: "Koopky CQB/Debug")]
	protected KK_EAttackDebug m_eKK_AttackDebug;

	[Attribute("2", UIWidgets.EditBox, "Attack engage initial duration (s)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackEngageInitial;

	[Attribute("6", UIWidgets.EditBox, "Attack engage interval (s)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackEngageInterval;

	[Attribute("2", UIWidgets.EditBox, "Attack engage repeat duration (s)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackEngageRepeat;

	[Attribute("9", UIWidgets.EditBox, "Attack close range (m). 0 never stops for range.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackCloseRange;

	[Attribute("6", UIWidgets.EditBox, "Cover recontact shoot (s). 0 always sprints to cover.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverRecontactShoot;

	[Attribute("1.2", UIWidgets.EditBox, "Return fire (s). 0 sends him to cover immediately.", category: "Koopky CQB/Attack")]
	protected float m_fKK_ReturnFire;

	[Attribute("2.75", UIWidgets.EditBox, "Cover stick distance (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverStick;

	[Attribute("60", UIWidgets.EditBox, "Attack combat sprint range (m). 0 turns off dynamic combat speed.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackSprintRange;

	[Attribute("20", UIWidgets.EditBox, "Attack combat walk range (m). 0 turns off walking.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackWalkRange;

	[Attribute("5", UIWidgets.EditBox, "Attack open-ground sprint radius (m). 0 turns off open-ground sprint.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackOpenCoverRadius;

	[Attribute("1", UIWidgets.CheckBox, "Engage on heard shot", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageHeardShot;

	[Attribute("1", UIWidgets.CheckBox, "Engage on suspected contact", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageSuspected;

	[Attribute("1", UIWidgets.CheckBox, "Engage on threatening shape", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageThreatening;

	[Attribute("1", UIWidgets.CheckBox, "Engage when hit", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageReturnHit;

	[Attribute("1", UIWidgets.CheckBox, "Engage when squadmate hit", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageHitMate;

	[Attribute("1", UIWidgets.CheckBox, "Engage on shot impact", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageShotImpact;

	[Attribute("1", UIWidgets.CheckBox, "Engage on heard path", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageHeardPath;

	[Attribute("8", UIWidgets.EditBox, "Heard shot memory (s). 0 forgets the shot immediately.", category: "Koopky CQB/Attack")]
	protected float m_fKK_HeardShot;

	[Attribute("8", UIWidgets.EditBox, "Attack finish distance (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackArrivalRadius;

	[Attribute("40", UIWidgets.EditBox, "Take cover return distance (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_TakeCoverReturn;

	[Attribute("12", UIWidgets.EditBox, "Cover rotate (s). 0 stays in the first cover.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverRotate;

	[Attribute("25", UIWidgets.EditBox, "Cover radius (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverRadius;

	[Attribute("6", UIWidgets.EditBox, "Cover rotate gap (m). 0 lets him pick the same spot again.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverRotateGap;

	[Attribute("0", UIWidgets.ComboBox, "Prefer cover toward the waypoint. Situation takes the nearest better cover. Destination takes a better spot only when it is closer to the waypoint.", "", ParamEnumArray.FromEnum(KK_ECoverSeek), category: "Koopky CQB/Attack")]
	protected KK_ECoverSeek m_eKK_CoverSeek;

	[Attribute("0", UIWidgets.CheckBox, "Attack contact maneuver. Pairs that are not engaging fan out toward the known enemy. Off, the push stays on the waypoint line.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackContactManeuver;

	[Attribute("18", UIWidgets.EditBox, "Attack contact flank (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackContactFlank;

	[Attribute("40", UIWidgets.EditBox, "Attack contact leash (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackContactLeash;

	[Attribute("8", UIWidgets.EditBox, "Attack contact memory (s). 0 uses only a man someone can see now.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackContactMemory;

	[Attribute("6", UIWidgets.EditBox, "Attack contact spread (m). 0 lets two soldiers share a spot.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackContactSpread;

	[Attribute("1", UIWidgets.CheckBox, "Stay sharp under fire", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SharpCombat;

	[Attribute("1", UIWidgets.CheckBox, "Custom CQB AI", category: "Koopky CQB/Combat")]
	protected bool m_bKK_RoomCombat;

	[Attribute("50", UIWidgets.EditBox, "CQB range (m). 0 does not plant or shoot on sight.", category: "Koopky CQB/Combat")]
	protected float m_fKK_RoomCombatRange;

	[Attribute("150", UIWidgets.EditBox, "Shot delay (ms). 0 fires on the next check.", category: "Koopky CQB/Combat")]
	protected float m_fKK_ShotDelay;

	[Attribute("1", UIWidgets.CheckBox, "Shot delay by skill", category: "Koopky CQB/Combat")]
	protected bool m_bKK_ShotDelaySkill;

	[Attribute("0", UIWidgets.CheckBox, "Sight conditions. After a clear ray, the soldier still has to pick the man out by light and concealment.", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SightConditions;

	[Attribute("0", UIWidgets.CheckBox, "Snap aim [Experimental]", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SnapAim;

	[Attribute("1", UIWidgets.CheckBox, "Snap aim error", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SnapAimError;

	[Attribute("0", UIWidgets.ComboBox, "Aim point", "", ParamEnumArray.FromEnum(KK_EAimMode), category: "Koopky CQB/Combat")]
	protected KK_EAimMode m_eKK_AimMode;

	[Attribute("1", UIWidgets.EditBox, "Unanswered fire time (s). 0 moves as soon as he starts the shot.", category: "Koopky CQB/Combat")]
	protected float m_fKK_BarrelStuck;

	[Attribute("2", UIWidgets.EditBox, "Relocate after unanswered fire (s)", category: "Koopky CQB/Combat")]
	protected float m_fKK_BarrelCool;

	[Attribute("2", UIWidgets.EditBox, "Lost contact look (s). 0 looks back along the route immediately.", category: "Koopky CQB/Combat")]
	protected float m_fKK_LostContactLook;

	[Attribute("75", UIWidgets.EditBox, "Shot check interval (ms)", category: "Koopky CQB/Combat")]
	protected float m_fKK_ShotInterval;

	[Attribute("2", UIWidgets.EditBox, "Shot men per frame. 0 checks everyone who is due.", category: "Koopky CQB/Combat")]
	protected float m_fKK_ShotMenPerTick;

	[Attribute("30", UIWidgets.EditBox, "Top off below (%). 0 skips the early top-off. An empty gun still reloads immediately.", category: "Koopky CQB/Combat")]
	protected float m_fKK_ReloadRemainder;

	[Attribute("8", UIWidgets.EditBox, "Reload after lost sight (s). 0 tops off as soon as sight is lost.", category: "Koopky CQB/Combat")]
	protected float m_fKK_OutOfSight;

	[Attribute("8", UIWidgets.EditBox, "Heal after hit (s). 0 lets him heal at once.", category: "Koopky CQB/Combat")]
	protected float m_fKK_HealAfterHit;

	[Attribute("0", UIWidgets.EditBox, "Combat heal blood (% remaining). 0 uses the game's own blood-loss line.", category: "Koopky CQB/Combat")]
	protected float m_fKK_CombatHealBlood;

	[Attribute("1", UIWidgets.CheckBox, "Run while reloading", category: "Koopky CQB/Combat")]
	protected bool m_bKK_ReloadCover;

	[Attribute("0", UIWidgets.CheckBox, "Sprint to cover [Experimental]", category: "Koopky CQB/Combat")]
	protected bool m_bKK_ReloadSprint;

	[Attribute("1", UIWidgets.CheckBox, "Sidearm, then release", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SidearmThenRelease;

	[Attribute("10", UIWidgets.EditBox, "Return after rearm (s). 0 puts him back on the next check.", category: "Koopky CQB/Combat")]
	protected float m_fKK_RearmReturn;

	[Attribute("1", UIWidgets.EditBox, "Recognition speed. 1 is normal.", category: "Koopky CQB/Combat")]
	protected float m_fKK_PerceptionFactor;

	[Attribute("1", UIWidgets.CheckBox, "Open doors ahead", category: "Koopky CQB/Movement")]
	protected bool m_bKK_OpenDoors;

	[Attribute("0", UIWidgets.ComboBox, "AI navigation improvements (clear and garrison)", "Off keeps normal collision. Make Way asks the person in front to step aside. Pass-through ignores character collision until he has walked clear. Clear and garrison only.", ParamEnumArray.FromEnum(KK_ENavMode), category: "Koopky CQB/Movement")]
	protected KK_ENavMode m_eKK_NavMode;

	[Attribute("0", UIWidgets.CheckBox, "Pass through characters", category: "Koopky CQB/Movement")]
	protected bool m_bKK_IgnoreSquadCollision;

	[Attribute("2", UIWidgets.EditBox, "Door search reach (m)", category: "Koopky CQB/Movement")]
	protected float m_fKK_DoorReach;

	[Attribute("0.2", UIWidgets.EditBox, "Door search interval (s)", category: "Koopky CQB/Movement")]
	protected float m_fKK_DoorSearchInterval;

	[Attribute("0.4", UIWidgets.EditBox, "Door search distance (m)", category: "Koopky CQB/Movement")]
	protected float m_fKK_DoorSearchDistance;

	[Attribute("0", UIWidgets.CheckBox, "Draw interior points", category: "Koopky CQB/Debug")]
	protected bool m_bKK_DebugDraw;

	[Attribute("0", UIWidgets.CheckBox, "Debug log", category: "Koopky CQB/Debug")]
	protected bool m_bKK_DebugLog;

	[Attribute("0", UIWidgets.CheckBox, "Performance log", category: "Koopky CQB/Debug")]
	protected bool m_bKK_PerformanceLog;

	[Attribute("0", UIWidgets.CheckBox, "Waypoint radial", category: "Koopky CQB/Debug")]
	protected bool m_bKK_WaypointAuthoring;

	[Attribute("20", UIWidgets.EditBox, "Sample attempts", category: "Koopky CQB/Debug")]
	protected int m_iKK_SampleAttempts;

	protected static const string KK_CONFIG_PATH = "$profile:KoopkyCQB/config.json";
	protected static const string KK_LEGACY_CONFIG_PATH = "$profile:KoopkyCQB_config.json";
	protected bool m_bKK_ConfigLoaded;
	protected string m_sKK_DefaultConfig;
	protected static bool s_bKK_DebugLog;
	protected static bool s_bKK_PerfLog;

	override void OnGameModeStart()
	{
		super.OnGameModeStart();
		KK_LoadConfigOnce();
	}

	protected void KK_LoadConfigOnce()
	{
		if (m_bKK_ConfigLoaded)
			return;

		KK_CaptureDefaults();
		s_bKK_DebugLog = m_bKK_DebugLog;
		s_bKK_PerfLog = m_bKK_PerformanceLog;

		if (!Replication.IsServer())
		{
			m_bKK_ConfigLoaded = true;
			KK_ReadAuthoringFlag();
			return;
		}

		m_bKK_ConfigLoaded = true;

		FileIO.MakeDirectory("$profile:KoopkyCQB");

		if (!FileIO.FileExists(KK_CONFIG_PATH))
		{
			if (FileIO.FileExists(KK_LEGACY_CONFIG_PATH))
			{
				SCR_JsonLoadContext legacy = new SCR_JsonLoadContext();
				if (legacy.LoadFromFile(KK_LEGACY_CONFIG_PATH))
					KK_ApplyConfig(legacy);
			}

			KK_WriteConfig();
		}

		KK_ImportConfig();
	}

	void KK_ExportConfig()
	{
		KK_WriteConfig();
	}

	void KK_ResetConfig()
	{
		KK_CaptureDefaults();

		SCR_JsonLoadContext context = new SCR_JsonLoadContext();
		if (!context.ImportFromString(m_sKK_DefaultConfig))
		{
			if (SCR_BaseGameMode.KK_LogEnabled())
				Print("KK: Failed to restore default config", LogLevel.ERROR);
			return;
		}

		KK_ApplyConfig(context);
		if (SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: Restored default scenario values");
	}

	void KK_ImportConfig()
	{
		SCR_JsonLoadContext context = new SCR_JsonLoadContext();
		if (!context.LoadFromFile(KK_CONFIG_PATH))
		{
			if (SCR_BaseGameMode.KK_LogEnabled())
				Print("KK: Failed to load " + KK_CONFIG_PATH, LogLevel.ERROR);
			return;
		}

		KK_ApplyConfig(context);
		if (SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: Imported config from " + KK_CONFIG_PATH);
	}

	protected void KK_ApplyConfig(notnull SCR_JsonLoadContext context)
	{
		if (context.StartObject("Interior"))
		{
			KK_ReadFloat(context, "HorizontalSpacing", m_fKK_HorizontalSpacing);
			KK_ReadFloat(context, "VerticalSpacing", m_fKK_VerticalSpacing);
			KK_ReadFloat(context, "DeduplicateDistance", m_fKK_DeduplicateDistance);
			KK_ReadFloat(context, "ClusterRadius", m_fKK_ClusterRadius);
			KK_ReadBool(context, "FilterUnreachableIslands", m_bKK_FilterUnreachableIslands);
			KK_ReadBool(context, "FilterBuildingSurfaces", m_bKK_FilterBuildingSurfaces);
			context.EndObject();
		}

		if (context.StartObject("Clear"))
		{
			KK_ReadBool(context, "GarrisonAfterClear", m_bKK_GarrisonAfterClear);
			KK_ReadBool(context, "StartFromOrder", m_bKK_StartFromOrder);
			KK_ReadFloat(context, "SearchRadius", m_fKK_ClearSearchRadius);
			KK_ReadFloat(context, "ArrivalRadius", m_fKK_ClearArrivalRadius);
			KK_ReadFloat(context, "SightVisitRange", m_fKK_SightVisitRange);
			KK_ReadFloat(context, "SightAimHeight", m_fKK_SightAimHeight);
			KK_ReadFloat(context, "SightRetry", m_fKK_SightRetry);
			KK_ReadBool(context, "StopWhenSeen", m_bKK_StopWhenSeen);
			KK_ReadFloat(context, "MovementTimeout", m_fKK_ClearMovementTimeout);
			KK_ReadFloat(context, "StuckTimeout", m_fKK_ClearStuckTimeout);
			KK_ReadInt(context, "MaximumRetries", m_iKK_ClearMaximumRetries);
			KK_ReadInt(context, "DeferRetries", m_iKK_ClearDeferRetries);
			KK_ReadBool(context, "FailCluster", m_bKK_ClearFailCluster);
			int spareMode = m_eKK_ClearSpareMode;
			KK_ReadInt(context, "SpareMode", spareMode);
			m_eKK_ClearSpareMode = KK_ClampSpareMode(spareMode);
			context.EndObject();
		}

		if (context.StartObject("Garrison"))
		{
			KK_ReadFloat(context, "SearchRadius", m_fKK_GarrisonSearchRadius);
			KK_ReadFloat(context, "ArrivalRadius", m_fKK_GarrisonArrivalRadius);
			KK_ReadFloat(context, "HoldRadius", m_fKK_HoldRadius);
			KK_ReadFloat(context, "AuthoredHoldRadius", m_fKK_AuthoredHoldRadius);
			KK_ReadFloat(context, "ReassignmentInterval", m_fKK_ReassignmentInterval);
			KK_ReadFloat(context, "RotateIntervalMin", m_fKK_RotateIntervalMin);
			KK_ReadFloat(context, "RotateIntervalMax", m_fKK_RotateIntervalMax);
			KK_ReadBool(context, "RotateDuringCombat", m_bKK_RotateDuringCombat);
			KK_ReadFloat(context, "MovementTimeout", m_fKK_GarrisonMovementTimeout);
			KK_ReadFloat(context, "StuckTimeout", m_fKK_GarrisonStuckTimeout);
			KK_ReadInt(context, "MaximumRetries", m_iKK_GarrisonMaximumRetries);
			KK_ReadBool(context, "FailCluster", m_bKK_GarrisonFailCluster);
			KK_ReadBool(context, "ClassifyOpenings", m_bKK_ClassifyOpenings);
			context.EndObject();
		}

		if (context.StartObject("Attack"))
		{
			KK_ReadFloat(context, "LaneOffset", m_fKK_AttackLaneOffset);
			KK_ReadFloat(context, "StepLength", m_fKK_AttackStepLength);
			KK_ReadFloat(context, "PairGap", m_fKK_AttackPairGap);
			KK_ReadFloat(context, "PairResume", m_fKK_AttackPairResume);
			KK_ReadFloat(context, "Pause", m_fKK_AttackPause);
			KK_ReadFloat(context, "CoverHandoff", m_fKK_CoverHandoff);
			KK_ReadBool(context, "AttackEngage", m_bKK_AttackEngage);
			KK_ReadBool(context, "AttackMedic", m_bKK_AttackMedic);
			KK_ReadBool(context, "AttackDisableCollision", m_bKK_AttackDisableCollision);
			KK_ReadAttackDebug(context);
			KK_ReadFloat(context, "AttackEngageInitial", m_fKK_AttackEngageInitial);
			KK_ReadFloat(context, "AttackEngageInterval", m_fKK_AttackEngageInterval);
			KK_ReadFloat(context, "AttackEngageRepeat", m_fKK_AttackEngageRepeat);
			KK_ReadFloat(context, "AttackCloseRange", m_fKK_AttackCloseRange);
			KK_ReadFloat(context, "CoverRecontactShoot", m_fKK_CoverRecontactShoot);
			KK_ReadFloat(context, "ReturnFire", m_fKK_ReturnFire);
			KK_ReadFloat(context, "CoverStick", m_fKK_CoverStick);
			KK_ReadFloat(context, "AttackSprintRange", m_fKK_AttackSprintRange);
			KK_ReadFloat(context, "AttackWalkRange", m_fKK_AttackWalkRange);
			KK_ReadFloat(context, "AttackOpenCoverRadius", m_fKK_AttackOpenCoverRadius);
			KK_ReadBool(context, "AttackEngageHeardShot", m_bKK_AttackEngageHeardShot);
			KK_ReadBool(context, "AttackEngageSuspected", m_bKK_AttackEngageSuspected);
			KK_ReadBool(context, "AttackEngageThreatening", m_bKK_AttackEngageThreatening);
			KK_ReadBool(context, "AttackEngageReturnHit", m_bKK_AttackEngageReturnHit);
			KK_ReadBool(context, "AttackEngageHitMate", m_bKK_AttackEngageHitMate);
			KK_ReadBool(context, "AttackEngageShotImpact", m_bKK_AttackEngageShotImpact);
			KK_ReadBool(context, "AttackEngageHeardPath", m_bKK_AttackEngageHeardPath);
			KK_ReadFloat(context, "HeardShot", m_fKK_HeardShot);
			KK_ReadFloat(context, "ArrivalRadius", m_fKK_AttackArrivalRadius);
			KK_ReadFloat(context, "TakeCoverReturn", m_fKK_TakeCoverReturn);
			KK_ReadFloat(context, "CoverRotate", m_fKK_CoverRotate);
			KK_ReadFloat(context, "CoverRadius", m_fKK_CoverRadius);
			KK_ReadFloat(context, "CoverRotateGap", m_fKK_CoverRotateGap);
			int coverSeek = 0;
			KK_ReadInt(context, "CoverSeek", coverSeek);
			m_eKK_CoverSeek = coverSeek;
			KK_ReadBool(context, "ContactManeuver", m_bKK_AttackContactManeuver);
			KK_ReadFloat(context, "ContactFlank", m_fKK_AttackContactFlank);
			KK_ReadFloat(context, "ContactLeash", m_fKK_AttackContactLeash);
			KK_ReadFloat(context, "ContactMemory", m_fKK_AttackContactMemory);
			KK_ReadFloat(context, "ContactSpread", m_fKK_AttackContactSpread);
			context.EndObject();
		}

		if (context.StartObject("Combat"))
		{
			KK_ReadBool(context, "SharpCombat", m_bKK_SharpCombat);
			KK_ReadBool(context, "RoomCombat", m_bKK_RoomCombat);
			KK_ReadFloat(context, "RoomCombatRange", m_fKK_RoomCombatRange);
			float shotDelayMs;
			if (context.ReadValue("ShotDelayMs", shotDelayMs))
				m_fKK_ShotDelay = shotDelayMs;
			else
			{
				float shotDelaySeconds;
				if (context.ReadValue("ShotDelay", shotDelaySeconds))
					m_fKK_ShotDelay = shotDelaySeconds * 1000;
			}
			m_fKK_ShotDelay = KK_ClampShotDelay(m_fKK_ShotDelay);
			KK_ReadBool(context, "ShotDelaySkill", m_bKK_ShotDelaySkill);
			KK_ReadBool(context, "SightConditions", m_bKK_SightConditions);
			KK_ReadBool(context, "SnapAim", m_bKK_SnapAim);
			KK_ReadBool(context, "SnapAimError", m_bKK_SnapAimError);
			KK_ReadAimMode(context);
			KK_ReadFloat(context, "BarrelStuck", m_fKK_BarrelStuck);
			KK_ReadFloat(context, "BarrelCool", m_fKK_BarrelCool);
			KK_ReadFloat(context, "LostContactLook", m_fKK_LostContactLook);
			KK_ReadFloat(context, "ShotInterval", m_fKK_ShotInterval);
			m_fKK_ShotInterval = KK_ClampShotInterval(m_fKK_ShotInterval);
			KK_ReadFloat(context, "ShotMenPerTick", m_fKK_ShotMenPerTick);
			m_fKK_ShotMenPerTick = KK_ClampShotMenPerTick(m_fKK_ShotMenPerTick);
			KK_ReadFloat(context, "ReloadRemainder", m_fKK_ReloadRemainder);
			KK_ReadFloat(context, "OutOfSight", m_fKK_OutOfSight);
			KK_ReadFloat(context, "HealAfterHit", m_fKK_HealAfterHit);
			KK_ReadFloat(context, "CombatHealBlood", m_fKK_CombatHealBlood);
			m_fKK_CombatHealBlood = KK_ClampCombatHealBlood(m_fKK_CombatHealBlood);
			KK_ReadBool(context, "ReloadCover", m_bKK_ReloadCover);
			KK_ReadBool(context, "ReloadSprint", m_bKK_ReloadSprint);
			KK_ReadBool(context, "SidearmThenRelease", m_bKK_SidearmThenRelease);
			KK_ReadFloat(context, "RearmReturn", m_fKK_RearmReturn);
			KK_ReadFloat(context, "PerceptionFactor", m_fKK_PerceptionFactor);
			KK_ReadBool(context, "OpenDoors", m_bKK_OpenDoors);
			KK_ReadNavMode(context);
			KK_ReadBool(context, "IgnoreSquadCollision", m_bKK_IgnoreSquadCollision);
			KK_ReadFloat(context, "DoorReach", m_fKK_DoorReach);
			KK_ReadFloat(context, "DoorSearchInterval", m_fKK_DoorSearchInterval);
			KK_ReadFloat(context, "DoorSearchDistance", m_fKK_DoorSearchDistance);
			context.EndObject();
		}

		if (context.StartObject("Debug"))
		{
			KK_ReadBool(context, "DebugDraw", m_bKK_DebugDraw);
			KK_ReadBool(context, "DebugLog", m_bKK_DebugLog);
			KK_ReadBool(context, "PerformanceLog", m_bKK_PerformanceLog);
			context.EndObject();
		}

		s_bKK_DebugLog = m_bKK_DebugLog;
		KK_CommitPerfLog(m_bKK_PerformanceLog);

		if (context.StartObject("Authoring"))
		{
			KK_ReadBool(context, "WaypointRadial", m_bKK_WaypointAuthoring);
			KK_ReadInt(context, "SampleAttempts", m_iKK_SampleAttempts);
			context.EndObject();
		}

		if (SCR_BaseGameMode.KK_LogEnabled())
			Print("KK: AI navigation improvements " + KK_NavModeLabel());
	}

	protected void KK_ReadAuthoringFlag()
	{
		if (!FileIO.FileExists(KK_CONFIG_PATH))
			return;

		SCR_JsonLoadContext context = new SCR_JsonLoadContext();
		if (!context.LoadFromFile(KK_CONFIG_PATH))
			return;

		if (context.StartObject("Debug"))
		{
			KK_ReadBool(context, "DebugLog", m_bKK_DebugLog);
			context.EndObject();
		}

		s_bKK_DebugLog = m_bKK_DebugLog;

		if (!context.StartObject("Authoring"))
			return;

		KK_ReadBool(context, "WaypointRadial", m_bKK_WaypointAuthoring);
		KK_ReadInt(context, "SampleAttempts", m_iKK_SampleAttempts);
		context.EndObject();
	}

	protected void KK_ReadFloat(
		notnull SCR_JsonLoadContext context,
		string name,
		out float value)
	{
		float read;
		if (context.ReadValue(name, read))
			value = read;
	}

	protected void KK_ReadInt(
		notnull SCR_JsonLoadContext context,
		string name,
		out int value)
	{
		int read;
		if (context.ReadValue(name, read))
			value = read;
	}

	protected void KK_ReadBool(
		notnull SCR_JsonLoadContext context,
		string name,
		out bool value)
	{
		bool read;
		if (context.ReadValue(name, read))
			value = read;
	}

	protected void KK_CaptureDefaults()
	{
		if (m_sKK_DefaultConfig)
			return;

		SCR_JsonSaveContext context = new SCR_JsonSaveContext();
		KK_WriteConfigValues(context);
		m_sKK_DefaultConfig = context.ExportToString();
	}

	protected void KK_WriteConfig()
	{
		FileIO.MakeDirectory("$profile:KoopkyCQB");

		SCR_JsonSaveContext context = new SCR_JsonSaveContext();
		KK_WriteConfigValues(context);

		if (!context.SaveToFile(KK_CONFIG_PATH))
		{
			if (SCR_BaseGameMode.KK_LogEnabled())
				Print("KK: Failed to write " + KK_CONFIG_PATH, LogLevel.ERROR);
		}
		else if (SCR_BaseGameMode.KK_LogEnabled())
		{
			Print("KK: Wrote config to " + KK_CONFIG_PATH);
		}
	}

	protected void KK_WriteConfigValues(notnull SCR_JsonSaveContext context)
	{
		context.StartObject("Interior");
		context.WriteValue("HorizontalSpacing", m_fKK_HorizontalSpacing);
		context.WriteValue("VerticalSpacing", m_fKK_VerticalSpacing);
		context.WriteValue("DeduplicateDistance", m_fKK_DeduplicateDistance);
		context.WriteValue("ClusterRadius", m_fKK_ClusterRadius);
		context.WriteValue("FilterUnreachableIslands", m_bKK_FilterUnreachableIslands);
		context.WriteValue("FilterBuildingSurfaces", m_bKK_FilterBuildingSurfaces);
		context.EndObject();

		context.StartObject("Clear");
		context.WriteValue("GarrisonAfterClear", m_bKK_GarrisonAfterClear);
		context.WriteValue("StartFromOrder", m_bKK_StartFromOrder);
		context.WriteValue("SearchRadius", m_fKK_ClearSearchRadius);
		context.WriteValue("ArrivalRadius", m_fKK_ClearArrivalRadius);
		context.WriteValue("SightVisitRange", m_fKK_SightVisitRange);
		context.WriteValue("SightAimHeight", m_fKK_SightAimHeight);
		context.WriteValue("SightRetry", m_fKK_SightRetry);
		context.WriteValue("StopWhenSeen", m_bKK_StopWhenSeen);
		context.WriteValue("MovementTimeout", m_fKK_ClearMovementTimeout);
		context.WriteValue("StuckTimeout", m_fKK_ClearStuckTimeout);
		context.WriteValue("MaximumRetries", m_iKK_ClearMaximumRetries);
		context.WriteValue("DeferRetries", m_iKK_ClearDeferRetries);
		context.WriteValue("FailCluster", m_bKK_ClearFailCluster);
		context.WriteValue("SpareMode", m_eKK_ClearSpareMode);
		context.EndObject();

		context.StartObject("Garrison");
		context.WriteValue("SearchRadius", m_fKK_GarrisonSearchRadius);
		context.WriteValue("ArrivalRadius", m_fKK_GarrisonArrivalRadius);
		context.WriteValue("HoldRadius", m_fKK_HoldRadius);
		context.WriteValue("AuthoredHoldRadius", m_fKK_AuthoredHoldRadius);
		context.WriteValue("ReassignmentInterval", m_fKK_ReassignmentInterval);
		context.WriteValue("RotateIntervalMin", m_fKK_RotateIntervalMin);
		context.WriteValue("RotateIntervalMax", m_fKK_RotateIntervalMax);
		context.WriteValue("RotateDuringCombat", m_bKK_RotateDuringCombat);
		context.WriteValue("MovementTimeout", m_fKK_GarrisonMovementTimeout);
		context.WriteValue("StuckTimeout", m_fKK_GarrisonStuckTimeout);
		context.WriteValue("MaximumRetries", m_iKK_GarrisonMaximumRetries);
		context.WriteValue("FailCluster", m_bKK_GarrisonFailCluster);
		context.WriteValue("ClassifyOpenings", m_bKK_ClassifyOpenings);
		context.EndObject();

		context.StartObject("Attack");
		context.WriteValue("LaneOffset", m_fKK_AttackLaneOffset);
		context.WriteValue("StepLength", m_fKK_AttackStepLength);
		context.WriteValue("PairGap", m_fKK_AttackPairGap);
		context.WriteValue("PairResume", m_fKK_AttackPairResume);
		context.WriteValue("Pause", m_fKK_AttackPause);
		context.WriteValue("CoverHandoff", m_fKK_CoverHandoff);
		context.WriteValue("AttackEngage", m_bKK_AttackEngage);
		context.WriteValue("AttackMedic", m_bKK_AttackMedic);
		context.WriteValue("AttackDisableCollision", m_bKK_AttackDisableCollision);
		context.WriteValue("AttackDebug", KK_GetAttackDebug());
		context.WriteValue("AttackEngageInitial", m_fKK_AttackEngageInitial);
		context.WriteValue("AttackEngageInterval", m_fKK_AttackEngageInterval);
		context.WriteValue("AttackEngageRepeat", m_fKK_AttackEngageRepeat);
		context.WriteValue("AttackCloseRange", m_fKK_AttackCloseRange);
		context.WriteValue("CoverRecontactShoot", m_fKK_CoverRecontactShoot);
		context.WriteValue("ReturnFire", m_fKK_ReturnFire);
		context.WriteValue("CoverStick", m_fKK_CoverStick);
		context.WriteValue("AttackSprintRange", m_fKK_AttackSprintRange);
		context.WriteValue("AttackWalkRange", m_fKK_AttackWalkRange);
		context.WriteValue("AttackOpenCoverRadius", m_fKK_AttackOpenCoverRadius);
		context.WriteValue("AttackEngageHeardShot", m_bKK_AttackEngageHeardShot);
		context.WriteValue("AttackEngageSuspected", m_bKK_AttackEngageSuspected);
		context.WriteValue("AttackEngageThreatening", m_bKK_AttackEngageThreatening);
		context.WriteValue("AttackEngageReturnHit", m_bKK_AttackEngageReturnHit);
		context.WriteValue("AttackEngageHitMate", m_bKK_AttackEngageHitMate);
		context.WriteValue("AttackEngageShotImpact", m_bKK_AttackEngageShotImpact);
		context.WriteValue("AttackEngageHeardPath", m_bKK_AttackEngageHeardPath);
		context.WriteValue("HeardShot", m_fKK_HeardShot);
		context.WriteValue("ArrivalRadius", m_fKK_AttackArrivalRadius);
		context.WriteValue("TakeCoverReturn", m_fKK_TakeCoverReturn);
		context.WriteValue("CoverRotate", m_fKK_CoverRotate);
		context.WriteValue("CoverRadius", m_fKK_CoverRadius);
		context.WriteValue("CoverRotateGap", m_fKK_CoverRotateGap);
		context.WriteValue("CoverSeek", (int)m_eKK_CoverSeek);
		context.WriteValue("ContactManeuver", m_bKK_AttackContactManeuver);
		context.WriteValue("ContactFlank", m_fKK_AttackContactFlank);
		context.WriteValue("ContactLeash", m_fKK_AttackContactLeash);
		context.WriteValue("ContactMemory", m_fKK_AttackContactMemory);
		context.WriteValue("ContactSpread", m_fKK_AttackContactSpread);
		context.EndObject();

		context.StartObject("Combat");
		context.WriteValue("SharpCombat", m_bKK_SharpCombat);
		context.WriteValue("RoomCombat", m_bKK_RoomCombat);
		context.WriteValue("RoomCombatRange", KK_GetRoomCombatRange());
		context.WriteValue("ShotDelayMs", KK_GetShotDelay());
		context.WriteValue("ShotDelaySkill", m_bKK_ShotDelaySkill);
		context.WriteValue("SightConditions", m_bKK_SightConditions);
		context.WriteValue("SnapAim", m_bKK_SnapAim);
		context.WriteValue("SnapAimError", m_bKK_SnapAimError);
		context.WriteValue("AimMode", KK_GetAimMode());
		context.WriteValue("BarrelStuck", KK_GetBarrelStuck());
		context.WriteValue("BarrelCool", KK_GetBarrelCool());
		context.WriteValue("LostContactLook", KK_GetLostContactLook());
		context.WriteValue("ShotInterval", KK_GetShotInterval());
		context.WriteValue("ShotMenPerTick", KK_GetShotMenPerTick());
		context.WriteValue("ReloadRemainder", m_fKK_ReloadRemainder);
		context.WriteValue("OutOfSight", m_fKK_OutOfSight);
		context.WriteValue("HealAfterHit", KK_GetHealAfterHit());
		context.WriteValue("CombatHealBlood", KK_GetCombatHealBlood());
		context.WriteValue("ReloadCover", m_bKK_ReloadCover);
		context.WriteValue("ReloadSprint", m_bKK_ReloadSprint);
		context.WriteValue("SidearmThenRelease", m_bKK_SidearmThenRelease);
		context.WriteValue("RearmReturn", m_fKK_RearmReturn);
		context.WriteValue("PerceptionFactor", m_fKK_PerceptionFactor);
		context.WriteValue("OpenDoors", m_bKK_OpenDoors);
		int navMode = KK_GetNavMode();
		context.WriteValue("NavMode", navMode);
		context.WriteValue("IgnoreSquadCollision", m_bKK_IgnoreSquadCollision);
		context.WriteValue("DoorReach", m_fKK_DoorReach);
		context.WriteValue("DoorSearchInterval", m_fKK_DoorSearchInterval);
		context.WriteValue("DoorSearchDistance", m_fKK_DoorSearchDistance);
		context.EndObject();

		context.StartObject("Debug");
		context.WriteValue("DebugDraw", m_bKK_DebugDraw);
		context.WriteValue("DebugLog", m_bKK_DebugLog);
		context.WriteValue("PerformanceLog", m_bKK_PerformanceLog);
		context.EndObject();

		context.StartObject("Authoring");
		context.WriteValue("WaypointRadial", m_bKK_WaypointAuthoring);
		context.WriteValue("SampleAttempts", m_iKK_SampleAttempts);
		context.EndObject();
	}

	static SCR_BaseGameMode Get()
	{
		return SCR_BaseGameMode.Cast(GetGame().GetGameMode());
	}

	float KK_GetHorizontalSpacing()
	{
		return m_fKK_HorizontalSpacing;
	}

	float KK_GetVerticalSpacing()
	{
		return m_fKK_VerticalSpacing;
	}

	float KK_GetDeduplicateDistance()
	{
		return m_fKK_DeduplicateDistance;
	}

	float KK_GetClusterRadius()
	{
		return m_fKK_ClusterRadius;
	}

	bool KK_GetFilterUnreachableIslands()
	{
		return m_bKK_FilterUnreachableIslands;
	}

	bool KK_GetFilterBuildingSurfaces()
	{
		return m_bKK_FilterBuildingSurfaces;
	}

	bool KK_GetGarrisonAfterClear()
	{
		return m_bKK_GarrisonAfterClear;
	}

	bool KK_GetStartFromOrder()
	{
		return m_bKK_StartFromOrder;
	}

	float KK_GetClearSearchRadius()
	{
		return m_fKK_ClearSearchRadius;
	}

	float KK_GetClearArrivalRadius()
	{
		return m_fKK_ClearArrivalRadius;
	}

	float KK_GetSightVisitRange()
	{
		return Math.Max(m_fKK_SightVisitRange, 0);
	}

	float KK_GetSightAimHeight()
	{
		return Math.Max(m_fKK_SightAimHeight, 0);
	}

	float KK_GetSightRetry()
	{
		return Math.Max(m_fKK_SightRetry, 0);
	}

	bool KK_GetStopWhenSeen()
	{
		return m_bKK_StopWhenSeen;
	}

	float KK_GetClearMovementTimeout()
	{
		return m_fKK_ClearMovementTimeout;
	}

	float KK_GetClearStuckTimeout()
	{
		return m_fKK_ClearStuckTimeout;
	}

	int KK_GetClearMaximumRetries()
	{
		return m_iKK_ClearMaximumRetries;
	}

	int KK_GetClearDeferRetries()
	{
		return Math.Max(m_iKK_ClearDeferRetries, 0);
	}

	bool KK_GetClearFailCluster()
	{
		return m_bKK_ClearFailCluster;
	}

	float KK_GetAttackLaneOffset()
	{
		return Math.Max(m_fKK_AttackLaneOffset, 4);
	}

	float KK_GetAttackStepLength()
	{
		return Math.Max(m_fKK_AttackStepLength, 8);
	}

	float KK_GetAttackPairGap()
	{
		return Math.Max(m_fKK_AttackPairGap, 8);
	}

	float KK_GetAttackPairResume()
	{
		return Math.Max(m_fKK_AttackPairResume, 0);
	}

	float KK_GetAttackPause()
	{
		return Math.Max(m_fKK_AttackPause, 0);
	}

	float KK_GetCoverHandoff()
	{
		return Math.Max(m_fKK_CoverHandoff, 0);
	}

	bool KK_GetAttackEngage()
	{
		return m_bKK_AttackEngage;
	}

	bool KK_GetAttackMedic()
	{
		return m_bKK_AttackMedic;
	}

	bool KK_GetAttackDisableCollision()
	{
		return m_bKK_AttackDisableCollision;
	}

	int KK_GetAttackDebug()
	{
		return KK_ClampAttackDebug(m_eKK_AttackDebug);
	}

	bool KK_AttackDebugOn()
	{
		return KK_GetAttackDebug() != KK_EAttackDebug.OFF;
	}

	bool KK_AttackDebugVerbose()
	{
		return KK_GetAttackDebug() == KK_EAttackDebug.VERBOSE;
	}

	float KK_GetAttackEngageInitial()
	{
		return Math.Max(m_fKK_AttackEngageInitial, 0);
	}

	float KK_GetAttackEngageInterval()
	{
		return Math.Max(m_fKK_AttackEngageInterval, 0);
	}

	float KK_GetAttackEngageRepeat()
	{
		return Math.Max(m_fKK_AttackEngageRepeat, 0);
	}

	float KK_GetAttackCloseRange()
	{
		return Math.Max(m_fKK_AttackCloseRange, 0);
	}

	float KK_GetCoverRecontactShoot()
	{
		return Math.Max(m_fKK_CoverRecontactShoot, 0);
	}

	float KK_GetReturnFire()
	{
		return Math.Max(m_fKK_ReturnFire, 0);
	}

	float KK_GetCoverStick()
	{
		return Math.Max(m_fKK_CoverStick, 1.25);
	}

	float KK_GetAttackSprintRange()
	{
		return Math.Max(m_fKK_AttackSprintRange, 0);
	}

	float KK_GetAttackWalkRange()
	{
		return Math.Max(m_fKK_AttackWalkRange, 0);
	}

	float KK_GetAttackOpenCoverRadius()
	{
		return Math.Max(m_fKK_AttackOpenCoverRadius, 0);
	}

	bool KK_GetAttackEngageHeardShot()
	{
		return m_bKK_AttackEngageHeardShot;
	}

	bool KK_GetAttackEngageSuspected()
	{
		return m_bKK_AttackEngageSuspected;
	}

	bool KK_GetAttackEngageThreatening()
	{
		return m_bKK_AttackEngageThreatening;
	}

	bool KK_GetAttackEngageReturnHit()
	{
		return m_bKK_AttackEngageReturnHit;
	}

	bool KK_GetAttackEngageHitMate()
	{
		return m_bKK_AttackEngageHitMate;
	}

	bool KK_GetAttackEngageShotImpact()
	{
		return m_bKK_AttackEngageShotImpact;
	}

	bool KK_GetAttackEngageHeardPath()
	{
		return m_bKK_AttackEngageHeardPath;
	}

	float KK_GetHeardShot()
	{
		return Math.Max(m_fKK_HeardShot, 0);
	}

	float KK_GetAttackArrivalRadius()
	{
		return Math.Max(m_fKK_AttackArrivalRadius, 3);
	}

	float KK_GetTakeCoverReturn()
	{
		return Math.Max(m_fKK_TakeCoverReturn, 3);
	}

	float KK_GetCoverRotate()
	{
		return Math.Max(m_fKK_CoverRotate, 0);
	}

	float KK_GetCoverRadius()
	{
		return Math.Max(m_fKK_CoverRadius, 5);
	}

	float KK_GetCoverRotateGap()
	{
		return Math.Max(m_fKK_CoverRotateGap, 0);
	}

	KK_ECoverSeek KK_GetCoverSeek()
	{
		if (m_eKK_CoverSeek == KK_ECoverSeek.DESTINATION)
			return KK_ECoverSeek.DESTINATION;

		return KK_ECoverSeek.SITUATION;
	}

	bool KK_GetAttackContactManeuver()
	{
		return m_bKK_AttackContactManeuver;
	}

	float KK_GetAttackContactFlank()
	{
		return Math.Max(m_fKK_AttackContactFlank, 4);
	}

	float KK_GetAttackContactLeash()
	{
		return Math.Max(m_fKK_AttackContactLeash, 8);
	}

	float KK_GetAttackContactMemory()
	{
		return Math.Max(m_fKK_AttackContactMemory, 0);
	}

	float KK_GetAttackContactSpread()
	{
		return Math.Max(m_fKK_AttackContactSpread, 0);
	}

	float KK_GetGarrisonSearchRadius()
	{
		return m_fKK_GarrisonSearchRadius;
	}

	float KK_GetGarrisonArrivalRadius()
	{
		return m_fKK_GarrisonArrivalRadius;
	}

	float KK_GetHoldRadius()
	{
		return m_fKK_HoldRadius;
	}

	float KK_GetAuthoredHoldRadius()
	{
		return Math.Max(m_fKK_AuthoredHoldRadius, 0.25);
	}

	float KK_GetReassignmentInterval()
	{
		return m_fKK_ReassignmentInterval;
	}

	float KK_GetRotateIntervalMin()
	{
		return m_fKK_RotateIntervalMin;
	}

	float KK_GetRotateIntervalMax()
	{
		return m_fKK_RotateIntervalMax;
	}

	bool KK_GetRotateDuringCombat()
	{
		return m_bKK_RotateDuringCombat;
	}

	float KK_GetGarrisonMovementTimeout()
	{
		return m_fKK_GarrisonMovementTimeout;
	}

	float KK_GetGarrisonStuckTimeout()
	{
		return m_fKK_GarrisonStuckTimeout;
	}

	int KK_GetGarrisonMaximumRetries()
	{
		return m_iKK_GarrisonMaximumRetries;
	}

	bool KK_GetGarrisonFailCluster()
	{
		return m_bKK_GarrisonFailCluster;
	}

	bool KK_GetClassifyOpenings()
	{
		return m_bKK_ClassifyOpenings;
	}

	bool KK_GetSharpCombat()
	{
		return m_bKK_SharpCombat;
	}

	bool KK_GetRoomCombat()
	{
		return m_bKK_RoomCombat;
	}

	float KK_GetRoomCombatRange()
	{
		return Math.Max(m_fKK_RoomCombatRange, 0);
	}

	float KK_GetShotDelay()
	{
		return KK_ClampShotDelay(m_fKK_ShotDelay);
	}

	bool KK_GetShotDelaySkill()
	{
		return m_bKK_ShotDelaySkill;
	}

	bool KK_GetSnapAim()
	{
		return m_bKK_SnapAim;
	}

	bool KK_GetSnapAimError()
	{
		return m_bKK_SnapAimError;
	}

	int KK_GetAimMode()
	{
		return KK_ClampAimMode(m_eKK_AimMode);
	}

	bool KK_GetSightConditions()
	{
		return m_bKK_SightConditions;
	}

	float KK_GetBarrelStuck()
	{
		return Math.Max(m_fKK_BarrelStuck, 0);
	}

	float KK_GetBarrelCool()
	{
		return Math.Max(m_fKK_BarrelCool, 0);
	}

	float KK_GetLostContactLook()
	{
		return Math.Max(m_fKK_LostContactLook, 0);
	}

	float KK_GetShotInterval()
	{
		return KK_ClampShotInterval(m_fKK_ShotInterval);
	}

	int KK_GetShotMenPerTick()
	{
		return (int)KK_ClampShotMenPerTick(m_fKK_ShotMenPerTick);
	}

	// 0 to 1. 0.3 means the loaded magazine is under 30 percent.
	float KK_GetReloadRemainder()
	{
		float percent = m_fKK_ReloadRemainder;
		if (percent < 0)
			return 0;

		if (percent > 100)
			return 1;

		return percent * 0.01;
	}

	float KK_GetOutOfSight()
	{
		return Math.Max(m_fKK_OutOfSight, 0);
	}

	float KK_GetHealAfterHit()
	{
		return Math.Max(m_fKK_HealAfterHit, 0);
	}

	float KK_GetCombatHealBlood()
	{
		return KK_ClampCombatHealBlood(m_fKK_CombatHealBlood);
	}

	bool KK_GetReloadCover()
	{
		return m_bKK_ReloadCover;
	}

	bool KK_GetReloadSprint()
	{
		return m_bKK_ReloadSprint;
	}

	bool KK_GetSidearmThenRelease()
	{
		return m_bKK_SidearmThenRelease;
	}

	float KK_GetRearmReturn()
	{
		return Math.Max(m_fKK_RearmReturn, 0);
	}

	float KK_GetPerceptionFactor()
	{
		return Math.Max(m_fKK_PerceptionFactor, 0);
	}

	bool KK_GetOpenDoors()
	{
		return m_bKK_OpenDoors;
	}

	int KK_GetNavMode()
	{
		return KK_ClampNavMode(m_eKK_NavMode);
	}

	bool KK_GetIgnoreSquadCollision()
	{
		return m_bKK_IgnoreSquadCollision;
	}

	float KK_GetDoorReach()
	{
		return Math.Max(m_fKK_DoorReach, 0.25);
	}

	float KK_GetDoorSearchInterval()
	{
		return Math.Max(m_fKK_DoorSearchInterval, 0);
	}

	float KK_GetDoorSearchDistance()
	{
		return Math.Max(m_fKK_DoorSearchDistance, 0);
	}

	bool KK_GetDebugDraw()
	{
		return m_bKK_DebugDraw;
	}

	bool KK_GetDebugLog()
	{
		return m_bKK_DebugLog;
	}

	// False skips Print, so the message is not built.
	static bool KK_LogEnabled()
	{
		return s_bKK_DebugLog;
	}

	bool KK_GetPerformanceLog()
	{
		return m_bKK_PerformanceLog;
	}

	// False skips the performance timings, same idea as the debug log.
	static bool KK_PerfLogEnabled()
	{
		return s_bKK_PerfLog;
	}

	bool KK_GetWaypointAuthoring()
	{
		return m_bKK_WaypointAuthoring;
	}

	int KK_GetSampleAttempts()
	{
		return Math.Max(m_iKK_SampleAttempts, 1);
	}

	void KK_SetHorizontalSpacing(float value) { m_fKK_HorizontalSpacing = value; }
	void KK_SetVerticalSpacing(float value) { m_fKK_VerticalSpacing = value; }
	void KK_SetDeduplicateDistance(float value) { m_fKK_DeduplicateDistance = value; }
	void KK_SetClusterRadius(float value) { m_fKK_ClusterRadius = value; }
	void KK_SetFilterUnreachableIslands(bool value) { m_bKK_FilterUnreachableIslands = value; }
	void KK_SetFilterBuildingSurfaces(bool value) { m_bKK_FilterBuildingSurfaces = value; }
	void KK_SetGarrisonAfterClear(bool value) { m_bKK_GarrisonAfterClear = value; }
	void KK_SetStartFromOrder(bool value) { m_bKK_StartFromOrder = value; }
	void KK_SetClearSearchRadius(float value) { m_fKK_ClearSearchRadius = value; }
	void KK_SetClearArrivalRadius(float value) { m_fKK_ClearArrivalRadius = value; }
	void KK_SetSightVisitRange(float value) { m_fKK_SightVisitRange = value; }
	void KK_SetSightAimHeight(float value) { m_fKK_SightAimHeight = value; }
	void KK_SetSightRetry(float value) { m_fKK_SightRetry = value; }
	void KK_SetStopWhenSeen(bool value) { m_bKK_StopWhenSeen = value; }
	void KK_SetClearMovementTimeout(float value) { m_fKK_ClearMovementTimeout = value; }
	void KK_SetClearStuckTimeout(float value) { m_fKK_ClearStuckTimeout = value; }
	void KK_SetClearMaximumRetries(int value) { m_iKK_ClearMaximumRetries = value; }
	void KK_SetClearDeferRetries(int value) { m_iKK_ClearDeferRetries = value; }
	void KK_SetClearFailCluster(bool value) { m_bKK_ClearFailCluster = value; }

	int KK_GetClearSpareMode()
	{
		return KK_ClampSpareMode(m_eKK_ClearSpareMode);
	}

	void KK_SetClearSpareMode(int value)
	{
		m_eKK_ClearSpareMode = KK_ClampSpareMode(value);
	}

	protected KK_EClearSpareMode KK_ClampSpareMode(int value)
	{
		if (value < 0 || value > KK_EClearSpareMode.SPREAD_PAIRS)
			return KK_EClearSpareMode.FREE_PAIRS;

		return value;
	}
	void KK_SetAttackLaneOffset(float value) { m_fKK_AttackLaneOffset = value; }
	void KK_SetAttackStepLength(float value) { m_fKK_AttackStepLength = value; }
	void KK_SetAttackPairGap(float value) { m_fKK_AttackPairGap = value; }
	void KK_SetAttackPairResume(float value) { m_fKK_AttackPairResume = value; }
	void KK_SetAttackPause(float value) { m_fKK_AttackPause = value; }
	void KK_SetCoverHandoff(float value) { m_fKK_CoverHandoff = value; }
	void KK_SetAttackEngage(bool value) { m_bKK_AttackEngage = value; }
	void KK_SetAttackMedic(bool value) { m_bKK_AttackMedic = value; }
	void KK_SetAttackDisableCollision(bool value) { m_bKK_AttackDisableCollision = value; }
	void KK_SetAttackDebug(int value) { m_eKK_AttackDebug = KK_ClampAttackDebug(value); }

	protected void KK_ReadAttackDebug(notnull SCR_JsonLoadContext context)
	{
		int mode = m_eKK_AttackDebug;
		if (context.ReadValue("AttackDebug", mode))
		{
			m_eKK_AttackDebug = KK_ClampAttackDebug(mode);
			return;
		}

		bool legacy;
		if (!context.ReadValue("AttackDebug", legacy))
			return;

		if (legacy)
			m_eKK_AttackDebug = KK_EAttackDebug.BASIC;
		else
			m_eKK_AttackDebug = KK_EAttackDebug.OFF;
	}

	protected KK_EAttackDebug KK_ClampAttackDebug(int value)
	{
		if (value == KK_EAttackDebug.BASIC)
			return KK_EAttackDebug.BASIC;

		if (value == KK_EAttackDebug.VERBOSE)
			return KK_EAttackDebug.VERBOSE;

		return KK_EAttackDebug.OFF;
	}
	void KK_SetAttackEngageInitial(float value) { m_fKK_AttackEngageInitial = value; }
	void KK_SetAttackEngageInterval(float value) { m_fKK_AttackEngageInterval = value; }
	void KK_SetAttackEngageRepeat(float value) { m_fKK_AttackEngageRepeat = value; }
	void KK_SetAttackCloseRange(float value) { m_fKK_AttackCloseRange = value; }
	void KK_SetCoverRecontactShoot(float value) { m_fKK_CoverRecontactShoot = value; }
	void KK_SetReturnFire(float value) { m_fKK_ReturnFire = value; }
	void KK_SetCoverStick(float value) { m_fKK_CoverStick = value; }
	void KK_SetAttackSprintRange(float value) { m_fKK_AttackSprintRange = value; }
	void KK_SetAttackWalkRange(float value) { m_fKK_AttackWalkRange = value; }
	void KK_SetAttackOpenCoverRadius(float value) { m_fKK_AttackOpenCoverRadius = value; }
	void KK_SetAttackEngageHeardShot(bool value) { m_bKK_AttackEngageHeardShot = value; }
	void KK_SetAttackEngageSuspected(bool value) { m_bKK_AttackEngageSuspected = value; }
	void KK_SetAttackEngageThreatening(bool value) { m_bKK_AttackEngageThreatening = value; }
	void KK_SetAttackEngageReturnHit(bool value) { m_bKK_AttackEngageReturnHit = value; }
	void KK_SetAttackEngageHitMate(bool value) { m_bKK_AttackEngageHitMate = value; }
	void KK_SetAttackEngageShotImpact(bool value) { m_bKK_AttackEngageShotImpact = value; }
	void KK_SetAttackEngageHeardPath(bool value) { m_bKK_AttackEngageHeardPath = value; }
	void KK_SetHeardShot(float value) { m_fKK_HeardShot = value; }
	void KK_SetAttackArrivalRadius(float value) { m_fKK_AttackArrivalRadius = value; }
	void KK_SetTakeCoverReturn(float value) { m_fKK_TakeCoverReturn = value; }
	void KK_SetCoverRotate(float value) { m_fKK_CoverRotate = value; }
	void KK_SetCoverRadius(float value) { m_fKK_CoverRadius = value; }
	void KK_SetCoverRotateGap(float value) { m_fKK_CoverRotateGap = value; }
	void KK_SetCoverSeek(int value)
	{
		if (value == KK_ECoverSeek.DESTINATION)
			m_eKK_CoverSeek = KK_ECoverSeek.DESTINATION;
		else
			m_eKK_CoverSeek = KK_ECoverSeek.SITUATION;
	}
	void KK_SetAttackContactManeuver(bool value) { m_bKK_AttackContactManeuver = value; }
	void KK_SetAttackContactFlank(float value) { m_fKK_AttackContactFlank = value; }
	void KK_SetAttackContactLeash(float value) { m_fKK_AttackContactLeash = value; }
	void KK_SetAttackContactMemory(float value) { m_fKK_AttackContactMemory = value; }
	void KK_SetAttackContactSpread(float value) { m_fKK_AttackContactSpread = value; }
	void KK_SetGarrisonSearchRadius(float value) { m_fKK_GarrisonSearchRadius = value; }
	void KK_SetGarrisonArrivalRadius(float value) { m_fKK_GarrisonArrivalRadius = value; }
	void KK_SetHoldRadius(float value) { m_fKK_HoldRadius = value; }
	void KK_SetAuthoredHoldRadius(float value) { m_fKK_AuthoredHoldRadius = value; }
	void KK_SetReassignmentInterval(float value) { m_fKK_ReassignmentInterval = value; }
	void KK_SetRotateIntervalMin(float value) { m_fKK_RotateIntervalMin = value; }
	void KK_SetRotateIntervalMax(float value) { m_fKK_RotateIntervalMax = value; }
	void KK_SetRotateDuringCombat(bool value) { m_bKK_RotateDuringCombat = value; }
	void KK_SetGarrisonMovementTimeout(float value) { m_fKK_GarrisonMovementTimeout = value; }
	void KK_SetGarrisonStuckTimeout(float value) { m_fKK_GarrisonStuckTimeout = value; }
	void KK_SetGarrisonMaximumRetries(int value) { m_iKK_GarrisonMaximumRetries = value; }
	void KK_SetGarrisonFailCluster(bool value) { m_bKK_GarrisonFailCluster = value; }
	void KK_SetClassifyOpenings(bool value) { m_bKK_ClassifyOpenings = value; }
	void KK_SetSharpCombat(bool value) { m_bKK_SharpCombat = value; }
	void KK_SetRoomCombat(bool value) { m_bKK_RoomCombat = value; }
	void KK_SetRoomCombatRange(float value) { m_fKK_RoomCombatRange = Math.Max(value, 0); }
	void KK_SetShotDelay(float value) { m_fKK_ShotDelay = KK_ClampShotDelay(value); }
	void KK_SetShotDelaySkill(bool value) { m_bKK_ShotDelaySkill = value; }
	void KK_SetSnapAim(bool value) { m_bKK_SnapAim = value; }
	void KK_SetSnapAimError(bool value) { m_bKK_SnapAimError = value; }
	void KK_SetAimMode(int value) { m_eKK_AimMode = KK_ClampAimMode(value); }

	protected void KK_ReadAimMode(notnull SCR_JsonLoadContext context)
	{
		int aimMode = m_eKK_AimMode;
		if (!context.ReadValue("AimMode", aimMode))
			return;

		m_eKK_AimMode = KK_ClampAimMode(aimMode);
	}

	protected KK_EAimMode KK_ClampAimMode(int value)
	{
		if (value == KK_EAimMode.HEAD_THEN_CHEST)
			return KK_EAimMode.HEAD_THEN_CHEST;

		if (value == KK_EAimMode.CHEST)
			return KK_EAimMode.CHEST;

		if (value == KK_EAimMode.HEAD)
			return KK_EAimMode.HEAD;

		if (value == KK_EAimMode.RANDOM)
			return KK_EAimMode.RANDOM;

		return KK_EAimMode.CHEST_THEN_HEAD;
	}

	void KK_SetSightConditions(bool value) { m_bKK_SightConditions = value; }
	void KK_SetBarrelStuck(float value) { m_fKK_BarrelStuck = Math.Max(value, 0); }
	void KK_SetBarrelCool(float value) { m_fKK_BarrelCool = Math.Max(value, 0); }
	void KK_SetLostContactLook(float value) { m_fKK_LostContactLook = Math.Max(value, 0); }
	void KK_SetShotInterval(float value) { m_fKK_ShotInterval = KK_ClampShotInterval(value); }
	void KK_SetShotMenPerTick(float value) { m_fKK_ShotMenPerTick = KK_ClampShotMenPerTick(value); }
	void KK_SetReloadRemainder(float value)
	{
		if (value < 0)
			value = 0;

		if (value > 100)
			value = 100;

		m_fKK_ReloadRemainder = value;
	}
	void KK_SetOutOfSight(float value) { m_fKK_OutOfSight = Math.Max(value, 0); }
	void KK_SetHealAfterHit(float value) { m_fKK_HealAfterHit = Math.Max(value, 0); }
	void KK_SetCombatHealBlood(float value) { m_fKK_CombatHealBlood = KK_ClampCombatHealBlood(value); }

	protected float KK_ClampCombatHealBlood(float value)
	{
		if (value < 0)
			return 0;

		if (value > 100)
			return 100;

		return value;
	}
	void KK_SetReloadCover(bool value) { m_bKK_ReloadCover = value; }
	void KK_SetReloadSprint(bool value) { m_bKK_ReloadSprint = value; }
	void KK_SetSidearmThenRelease(bool value) { m_bKK_SidearmThenRelease = value; }
	void KK_SetRearmReturn(float value) { m_fKK_RearmReturn = Math.Max(value, 0); }

	protected float KK_ClampShotDelay(float value)
	{
		if (value < 0)
			return 0;

		if (value > 2000)
			return 2000;

		return value;
	}

	protected float KK_ClampShotInterval(float value)
	{
		if (value < 50)
			return 50;

		if (value > 100)
			return 100;

		return value;
	}

	protected float KK_ClampShotMenPerTick(float value)
	{
		if (value < 0)
			return 0;

		if (value > 24)
			return 24;

		return Math.Round(value);
	}
	void KK_SetPerceptionFactor(float value) { m_fKK_PerceptionFactor = value; }
	void KK_SetOpenDoors(bool value) { m_bKK_OpenDoors = value; }
	void KK_SetNavMode(int value) { m_eKK_NavMode = KK_ClampNavMode(value); }

	protected void KK_ReadNavMode(notnull SCR_JsonLoadContext context)
	{
		int navMode = m_eKK_NavMode;
		if (context.ReadValue("NavMode", navMode))
		{
			m_eKK_NavMode = KK_ClampNavMode(navMode);
			return;
		}

		bool legacy;
		if (context.ReadValue("NavImprovements", legacy) && legacy)
			m_eKK_NavMode = KK_ENavMode.MAKE_WAY;
	}

	protected string KK_NavModeLabel()
	{
		if (m_eKK_NavMode == KK_ENavMode.MAKE_WAY)
			return "Make Way";

		if (m_eKK_NavMode == KK_ENavMode.PASS_THROUGH)
			return "Pass-through";

		return "Off";
	}

	protected KK_ENavMode KK_ClampNavMode(int value)
	{
		if (value == KK_ENavMode.MAKE_WAY)
			return KK_ENavMode.MAKE_WAY;

		if (value == KK_ENavMode.PASS_THROUGH)
			return KK_ENavMode.PASS_THROUGH;

		return KK_ENavMode.OFF;
	}
	void KK_SetIgnoreSquadCollision(bool value) { m_bKK_IgnoreSquadCollision = value; }
	void KK_SetDoorReach(float value) { m_fKK_DoorReach = value; }
	void KK_SetDoorSearchInterval(float value) { m_fKK_DoorSearchInterval = value; }
	void KK_SetDoorSearchDistance(float value) { m_fKK_DoorSearchDistance = value; }
	void KK_SetDebugDraw(bool value) { m_bKK_DebugDraw = value; }
	void KK_SetDebugLog(bool value)
	{
		m_bKK_DebugLog = value;
		s_bKK_DebugLog = value;
	}

	void KK_SetPerformanceLog(bool value)
	{
		m_bKK_PerformanceLog = value;
		KK_CommitPerfLog(value);
	}

	protected void KK_CommitPerfLog(bool value)
	{
		if (value == s_bKK_PerfLog)
			return;

		s_bKK_PerfLog = value;
		if (value)
			Print("KK perf: logging on");
		else
			KK_PerfLog.Reset();
	}
	void KK_SetWaypointAuthoring(bool value) { m_bKK_WaypointAuthoring = value; }
	void KK_SetSampleAttempts(int value) { m_iKK_SampleAttempts = Math.Max(value, 1); }
}

class KK_SavedCollision
{
	IEntity m_Entity;
	int m_iBodyMask;
	int m_iAppliedMask;
	ref array<int> m_aGeomMasks = {};
	bool m_bLogged;
	bool m_bPassHold;
}

class KK_SquadCollision
{
	protected static ref map<AIAgent, ref KK_SavedCollision> s_Saved =
		new map<AIAgent, ref KK_SavedCollision>();
	protected static ref array<AIAgent> s_TickAgents = new array<AIAgent>();

	protected static bool s_bTicking;
	protected static bool s_bLoggedOff;

	static void Apply(notnull AIAgent agent)
	{
		if (!Enabled())
		{
			if (!s_bLoggedOff && SCR_BaseGameMode.KK_LogEnabled())
			{
				s_bLoggedOff = true;
				Print("KK: Pass through characters is off");
			}

			if (PassHoldKept(agent))
				return;

			Restore(agent);
			return;
		}

		BeginGhost(agent);
	}

	// Drops character collision for one soldier until ReleaseHold.
	// The layer applies to every character, not one opponent.
	static bool Hold(notnull AIAgent agent)
	{
		if (!BeginGhost(agent))
			return false;

		KK_SavedCollision saved = s_Saved.Get(agent);
		if (!saved)
			return false;

		saved.m_bPassHold = true;
		return true;
	}

	static void ReleaseHold(AIAgent agent)
	{
		if (!agent || !s_Saved.Contains(agent))
			return;

		KK_SavedCollision saved = s_Saved.Get(agent);
		if (!saved || !saved.m_bPassHold)
			return;

		saved.m_bPassHold = false;
		if (Enabled())
			return;

		Restore(agent);
	}

	protected static bool BeginGhost(notnull AIAgent agent)
	{
		IEntity entity = agent.GetControlledEntity();
		if (!entity || IsPlayer(entity))
		{
			Restore(agent);
			return false;
		}

		Physics physics = entity.GetPhysics();
		if (!physics)
			return false;

		KK_SavedCollision saved;
		if (s_Saved.Contains(agent))
			saved = s_Saved.Get(agent);

		if (saved && saved.m_Entity != entity)
		{
			WriteBack(saved);
			s_Saved.Remove(agent);
			saved = null;
		}

		if (!saved)
		{
			saved = Capture(entity, physics);
			s_Saved.Set(agent, saved);
		}

		Ghost(entity, physics, saved);
		EnsureTick();
		return true;
	}

	protected static bool PassHoldKept(notnull AIAgent agent)
	{
		if (!NavPassThrough())
			return false;

		KK_SavedCollision saved = s_Saved.Get(agent);
		return saved && saved.m_bPassHold;
	}

	protected static bool NavPassThrough()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return false;

		if (mode.KK_GetNavMode() == KK_ENavMode.PASS_THROUGH)
			return true;

		return mode.KK_GetAttackDisableCollision();
	}

	static void Restore(AIAgent agent)
	{
		if (!agent || !s_Saved.Contains(agent))
			return;

		KK_SavedCollision saved = s_Saved.Get(agent);
		s_Saved.Remove(agent);

		if (saved)
			WriteBack(saved);
	}

	static void Tick()
	{
		if (s_Saved.Count() == 0)
		{
			GetGame().GetCallqueue().Remove(Tick);
			s_bTicking = false;
			return;
		}

		s_TickAgents.Clear();
		for (int i = 0; i < s_Saved.Count(); i++)
			s_TickAgents.Insert(s_Saved.GetKey(i));

		foreach (AIAgent agent : s_TickAgents)
		{
			if (!agent)
			{
				s_Saved.Remove(agent);
				continue;
			}

			KK_SavedCollision saved = s_Saved.Get(agent);
			IEntity entity = agent.GetControlledEntity();
			if (!saved || !entity || entity != saved.m_Entity || IsPlayer(entity))
			{
				if (saved)
					WriteBack(saved);

				s_Saved.Remove(agent);
				continue;
			}

			Physics physics = entity.GetPhysics();
			if (!physics)
				continue;

			if (physics.GetInteractionLayer() == saved.m_iAppliedMask)
				continue;

			Ghost(entity, physics, saved);
		}
	}

	protected static void EnsureTick()
	{
		if (s_bTicking)
			return;

		s_bTicking = true;
		GetGame().GetCallqueue().CallLater(Tick, 0, true);
	}

	protected static KK_SavedCollision Capture(
		notnull IEntity entity,
		notnull Physics physics)
	{
		KK_SavedCollision saved = new KK_SavedCollision();
		saved.m_Entity = entity;
		saved.m_iBodyMask = physics.GetInteractionLayer();

		int count = physics.GetNumGeoms();
		for (int i = 0; i < count; i++)
			saved.m_aGeomMasks.Insert(physics.GetGeomInteractionLayer(i));

		return saved;
	}

	protected static void Ghost(
		notnull IEntity entity,
		notnull Physics physics,
		notnull KK_SavedCollision saved)
	{
		int previous = physics.GetInteractionLayer();
		int next = WithoutCharacters(previous);
		if (next != previous)
			physics.SetInteractionLayer(next);

		int geomCount = physics.GetNumGeoms();
		int i;
		for (i = 0; i < geomCount; i++)
		{
			int mask = physics.GetGeomInteractionLayer(i);
			if (i >= saved.m_aGeomMasks.Count())
				saved.m_aGeomMasks.Insert(mask);
		}

		physics.SetInteractionLayer(EPhysicsLayerDefs.CharNoCollide);

		int savedCount = saved.m_aGeomMasks.Count();
		if (savedCount < geomCount)
			geomCount = savedCount;

		for (i = 0; i < geomCount; i++)
		{
			int original = saved.m_aGeomMasks[i];
			if ((original & EPhysicsLayerDefs.FireGeometry) == 0)
				continue;

			int stripped = WithoutCharacters(original);
			if (stripped != physics.GetGeomInteractionLayer(i))
				physics.SetGeomInteractionLayer(i, stripped);
		}

		saved.m_iAppliedMask = physics.GetInteractionLayer();

		if (saved.m_bLogged || !SCR_BaseGameMode.KK_LogEnabled())
			return;

		saved.m_bLogged = true;
		PrintFormat(
			"KK: Pass through body %1 -> %2, still blocks characters=%3",
			previous,
			saved.m_iAppliedMask,
			BlocksCharacters(physics)
		);
	}

	protected static bool BlocksCharacters(notnull Physics physics)
	{
		return physics.HasInteractionEnabled(EPhysicsLayerDefs.Character)
			|| physics.HasInteractionEnabled(EPhysicsLayerDefs.CharacterAI);
	}

	protected static bool Enabled()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return false;

		return mode.KK_GetIgnoreSquadCollision();
	}

	protected static bool IsPlayer(notnull IEntity entity)
	{
		CharacterControllerComponent controller =
			CharacterControllerComponent.Cast(
				entity.FindComponent(CharacterControllerComponent)
			);

		return controller && controller.IsPlayerControlled();
	}

	protected static bool IsCharacterLayer(int mask)
	{
		return mask == EPhysicsLayerDefs.Character
			|| mask == EPhysicsLayerDefs.CharacterAI
			|| mask == EPhysicsLayerPresets.Character
			|| mask == EPhysicsLayerPresets.CharacterAI;
	}

	protected static int WithoutCharacters(int mask)
	{
		int fire = mask & EPhysicsLayerDefs.FireGeometry;

		if (IsCharacterLayer(mask))
			return EPhysicsLayerDefs.CharNoCollide | fire;

		int characterBits =
			EPhysicsLayerDefs.Character | EPhysicsLayerDefs.CharacterAI;

		if ((mask & characterBits) == 0)
			return mask;

		mask &= ~characterBits;
		mask |= fire;
		if ((EPhysicsLayerDefs.CharNoCollide & characterBits) == 0)
			mask |= EPhysicsLayerDefs.CharNoCollide;

		if (mask == 0)
			return EPhysicsLayerDefs.CharNoCollide | fire;

		return mask;
	}

	protected static void WriteBack(notnull KK_SavedCollision saved)
	{
		if (!saved.m_Entity)
			return;

		Physics physics = saved.m_Entity.GetPhysics();
		if (!physics)
			return;

		physics.SetInteractionLayer(saved.m_iBodyMask);

		int count = physics.GetNumGeoms();
		int savedCount = saved.m_aGeomMasks.Count();
		if (savedCount < count)
			count = savedCount;

		for (int i = 0; i < count; i++)
			physics.SetGeomInteractionLayer(i, saved.m_aGeomMasks[i]);
	}
}

class KK_PerceptionBoost
{
	protected static ref set<IEntity> s_ActiveSoldiers = new set<IEntity>();

	static bool IsActiveSoldier(IEntity controlledEntity)
	{
		return controlledEntity && s_ActiveSoldiers.Contains(controlledEntity);
	}

	static bool UseSharpCombat()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return true;

		return mode.KK_GetSharpCombat();
	}

	static void Apply(notnull AIAgent agent, notnull map<AIAgent, float> saved)
	{
		if (!KK_Passage.PassThrough())
			KK_Passage.ReleasePass(agent);

		KK_SquadCollision.Apply(agent);

		SCR_AICombatComponent combat = Combat(agent);
		if (!combat)
			return;

		IEntity controlledEntity = agent.GetControlledEntity();
		if (controlledEntity)
			s_ActiveSoldiers.Insert(controlledEntity);

		ApplyRecognition(agent, saved);
	}

	// The recognition multiplier only. Attack uses this. Clear and garrison
	// also change how squadmates collide, and that stays in Apply.
	static void ApplyRecognition(notnull AIAgent agent, notnull map<AIAgent, float> saved)
	{
		SCR_AICombatComponent combat = Combat(agent);
		if (!combat)
			return;

		if (!saved.Contains(agent))
			saved.Set(agent, combat.GetPerceptionFactor());

		float factor = Factor();
		if (combat.GetPerceptionFactor() != factor)
			combat.SetPerceptionFactor(factor);

		RefreshThreatPerception(agent, combat);
	}

	// Puts the combat multiplier back. Does not touch collision. The caller
	// refreshes perception after the attack flag is cleared.
	static void RestoreRecognition(AIAgent agent, notnull map<AIAgent, float> saved)
	{
		if (!agent || !saved.Contains(agent))
			return;

		float previous = saved.Get(agent);
		saved.Remove(agent);

		SCR_AICombatComponent combat = Combat(agent);
		if (combat)
			combat.SetPerceptionFactor(previous);
	}

	static void Restore(AIAgent agent, notnull map<AIAgent, float> saved)
	{
		KK_SquadCollision.Restore(agent);

		if (!agent || !saved.Contains(agent))
			return;

		float previous = saved.Get(agent);
		saved.Remove(agent);

		IEntity controlledEntity = agent.GetControlledEntity();
		if (controlledEntity)
			s_ActiveSoldiers.RemoveItem(controlledEntity);

		SCR_AICombatComponent combat = Combat(agent);
		if (combat)
			combat.SetPerceptionFactor(previous);
	}

	static void RestoreAll(notnull map<AIAgent, float> saved)
	{
		array<AIAgent> agents = {};

		for (int i = 0; i < saved.Count(); i++)
			agents.Insert(saved.GetKey(i));

		foreach (AIAgent agent : agents)
			Restore(agent, saved);
	}

	protected static float Factor()
	{
		SCR_BaseGameMode mode = SCR_BaseGameMode.Get();
		if (!mode)
			return 1;

		return mode.KK_GetPerceptionFactor();
	}

	protected static SCR_AICombatComponent Combat(notnull AIAgent agent)
	{
		IEntity controlledEntity = agent.GetControlledEntity();
		if (!controlledEntity)
			return null;

		return SCR_AICombatComponent.Cast(
			controlledEntity.FindComponent(SCR_AICombatComponent)
		);
	}

	protected static void RefreshThreatPerception(
		notnull AIAgent agent,
		notnull SCR_AICombatComponent combat)
	{
		SCR_ChimeraAIAgent soldier = SCR_ChimeraAIAgent.Cast(agent);
		if (!soldier || !soldier.m_UtilityComponent)
			return;

		if (
			!soldier.m_UtilityComponent.m_PerceptionComponent ||
			!soldier.m_UtilityComponent.m_ThreatSystem
		)
			return;

		combat.UpdatePerceptionFactor(
			soldier.m_UtilityComponent.m_PerceptionComponent,
			soldier.m_UtilityComponent.m_ThreatSystem
		);
	}
}

class KK_CQBOrders
{
	static void NoteOrderBuilding(
		IEntity groupEntity,
		BaseBuilding building,
		bool locked,
		vector orderAim = "0 0 0",
		bool hasOrderAim = false)
	{
		NotePending(
			ResolveGroup(groupEntity),
			building,
			locked,
			orderAim,
			hasOrderAim
		);
	}

	static void ClearNotedOrder(IEntity groupEntity)
	{
		ClearPending(ResolveGroup(groupEntity));
	}

	protected static void NotePending(
		SCR_AIGroup group,
		BaseBuilding building,
		bool locked,
		vector orderAim = "0 0 0",
		bool hasOrderAim = false)
	{
		if (!group)
			return;

		KK_BuildingResolver.SetPendingOrder(
			group,
			building,
			locked,
			orderAim,
			hasOrderAim
		);

		SCR_AIGroup slave = group.GetSlave();
		if (slave && slave != group)
		{
			KK_BuildingResolver.SetPendingOrder(
				slave,
				building,
				locked,
				orderAim,
				hasOrderAim
			);
		}
	}

	protected static void ClearPending(SCR_AIGroup group)
	{
		if (!group)
			return;

		KK_BuildingResolver.ClearPendingOrder(group);

		SCR_AIGroup slave = group.GetSlave();
		if (slave && slave != group)
			KK_BuildingResolver.ClearPendingOrder(slave);
	}

	static void ApplyLatestClear(
		IEntity groupEntity,
		vector position,
		BaseBuilding building = null,
		bool locked = false,
		vector orderAim = "0 0 0",
		bool hasOrderAim = false)
	{
		KK_ClearBuildingWaypoint waypoint = KK_ClearBuildingWaypoint.Cast(
			FindNearestWaypoint(groupEntity, position, true)
		);

		if (!waypoint)
			return;

		waypoint.ApplyScenarioSettings();
		waypoint.SetOrderBuilding(building, locked);
		if (hasOrderAim)
			waypoint.SetOrderAim(orderAim);

		ClearPending(ResolveGroup(groupEntity));
	}

	static void ApplyLatestGarrison(
		IEntity groupEntity,
		vector position,
		BaseBuilding building = null,
		bool locked = false)
	{
		KK_GarrisonBuildingWaypoint waypoint =
			KK_GarrisonBuildingWaypoint.Cast(
				FindNearestWaypoint(groupEntity, position, false)
			);

		if (!waypoint)
			return;

		waypoint.ApplyScenarioSettings();
		waypoint.SetOrderBuilding(building, locked);
		ClearPending(ResolveGroup(groupEntity));
	}

	static void NoteAttackPace(IEntity groupEntity, KK_EAttackPace pace)
	{
		NoteAttackPaceOn(ResolveGroup(groupEntity), pace);
	}

	static void ClearAttackPace(IEntity groupEntity)
	{
		ClearAttackPaceOn(ResolveGroup(groupEntity));
	}

	static bool ConsumeAttackPace(SCR_AIGroup group, out KK_EAttackPace pace)
	{
		pace = KK_EAttackPace.ADVANCE;
		if (!group || !s_mAttackPace || !s_mAttackPace.Contains(group))
			return false;

		int noted = s_mAttackPace.Get(group);
		s_mAttackPace.Remove(group);

		if (noted == KK_EAttackPace.BOUND)
			pace = KK_EAttackPace.BOUND;
		else if (noted == KK_EAttackPace.TAKE_COVER)
			pace = KK_EAttackPace.TAKE_COVER;

		return true;
	}

	static void ApplyLatestAttack(
		IEntity groupEntity,
		vector position,
		KK_EAttackPace pace)
	{
		KK_AttackWaypoint waypoint = KK_AttackWaypoint.Cast(
			FindNearestAttack(groupEntity, position)
		);

		if (waypoint)
		{
			waypoint.ApplyScenarioSettings();
			waypoint.SetPace(pace);
		}

		ClearAttackPaceOn(ResolveGroup(groupEntity));
	}

	protected static void NoteAttackPaceOn(SCR_AIGroup group, KK_EAttackPace pace)
	{
		if (!group)
			return;

		if (!s_mAttackPace)
			s_mAttackPace = new map<SCR_AIGroup, int>();

		int stored = KK_EAttackPace.ADVANCE;
		if (pace == KK_EAttackPace.BOUND)
			stored = KK_EAttackPace.BOUND;
		else if (pace == KK_EAttackPace.TAKE_COVER)
			stored = KK_EAttackPace.TAKE_COVER;

		s_mAttackPace.Set(group, stored);

		SCR_AIGroup slave = group.GetSlave();
		if (slave && slave != group)
			s_mAttackPace.Set(slave, stored);
	}

	protected static void ClearAttackPaceOn(SCR_AIGroup group)
	{
		if (!group || !s_mAttackPace)
			return;

		if (s_mAttackPace.Contains(group))
			s_mAttackPace.Remove(group);

		SCR_AIGroup slave = group.GetSlave();
		if (slave && slave != group && s_mAttackPace.Contains(slave))
			s_mAttackPace.Remove(slave);
	}

	protected static AIWaypoint FindNearestAttack(
		IEntity groupEntity,
		vector position)
	{
		SCR_AIGroup group = ResolveGroup(groupEntity);
		if (!group)
			return null;

		AIWaypoint nearest = FindNearestAttackOn(group, position);
		if (nearest)
			return nearest;

		SCR_AIGroup slave = group.GetSlave();
		if (!slave || slave == group)
			return null;

		return FindNearestAttackOn(slave, position);
	}

	protected static AIWaypoint FindNearestAttackOn(
		notnull SCR_AIGroup group,
		vector position)
	{
		array<AIWaypoint> waypoints = {};
		group.GetWaypoints(waypoints);

		AIWaypoint nearest;
		float nearestDistance = 25;

		foreach (AIWaypoint waypoint : waypoints)
		{
			if (!waypoint || !KK_AttackWaypoint.Cast(waypoint))
				continue;

			if (IsReplacedOrder(waypoint))
				continue;

			float distance = vector.Distance(waypoint.GetOrigin(), position);
			if (distance >= nearestDistance)
				continue;

			nearestDistance = distance;
			nearest = waypoint;
		}

		return nearest;
	}

	protected static AIWaypoint FindNearestWaypoint(
		IEntity groupEntity,
		vector position,
		bool clearWaypoint)
	{
		SCR_AIGroup group = ResolveGroup(groupEntity);
		if (!group)
			return null;

		AIWaypoint nearest = FindNearestOn(
			group,
			position,
			clearWaypoint
		);

		if (nearest)
			return nearest;

		SCR_AIGroup slave = group.GetSlave();
		if (!slave || slave == group)
			return null;

		return FindNearestOn(slave, position, clearWaypoint);
	}

	protected static AIWaypoint FindNearestOn(
		notnull SCR_AIGroup group,
		vector position,
		bool clearWaypoint)
	{
		array<AIWaypoint> waypoints = {};
		group.GetWaypoints(waypoints);

		AIWaypoint nearest;
		float nearestDistance = 25;

		foreach (AIWaypoint waypoint : waypoints)
		{
			if (!waypoint)
				continue;

			if (clearWaypoint)
			{
				if (!KK_ClearBuildingWaypoint.Cast(waypoint))
					continue;
			}
			else if (!KK_GarrisonBuildingWaypoint.Cast(waypoint))
			{
				continue;
			}

			if (IsReplacedOrder(waypoint))
				continue;

			float distance = vector.Distance(waypoint.GetOrigin(), position);
			if (distance >= nearestDistance)
				continue;

			nearestDistance = distance;
			nearest = waypoint;
		}

		return nearest;
	}

	protected static SCR_AIGroup ResolveGroup(IEntity entity)
	{
		SCR_AIGroup group = SCR_AIGroup.Cast(entity);
		if (group)
			return group;

		if (!entity)
			return null;

		AIControlComponent control = AIControlComponent.Cast(
			entity.FindComponent(AIControlComponent)
		);

		if (!control)
			return null;

		AIAgent agent = control.GetAIAgent();
		if (!agent)
			return null;

		return SCR_AIGroup.Cast(agent.GetParentGroup());
	}

	protected static int s_iRetiring;
	protected static bool s_bEditorQueuePlace;
	protected static ref map<SCR_AIGroup, int> s_mAttackPace =
		new map<SCR_AIGroup, int>();

	// Game Master sets this around the add. Left Ctrl+click passes queue,
	// and that add has to leave the orders already on the group alone.
	static void SetEditorQueuePlace(bool queue)
	{
		s_bEditorQueuePlace = queue;
	}

	static bool IsEditorQueuePlace()
	{
		return s_bEditorQueuePlace;
	}

	static bool IsRetiringOrder()
	{
		return s_iRetiring > 0;
	}

	static bool IsBuildingOrder(AIWaypoint waypoint)
	{
		return KK_ClearBuildingWaypoint.Cast(waypoint) ||
			KK_GarrisonBuildingWaypoint.Cast(waypoint) ||
			KK_AttackWaypoint.Cast(waypoint);
	}

	static bool IsReplacedOrder(AIWaypoint waypoint)
	{
		KK_ClearBuildingWaypoint clear =
			KK_ClearBuildingWaypoint.Cast(waypoint);
		if (clear)
			return clear.IsReplaced();

		KK_GarrisonBuildingWaypoint garrison =
			KK_GarrisonBuildingWaypoint.Cast(waypoint);
		if (garrison)
			return garrison.IsReplaced();

		KK_AttackWaypoint attack = KK_AttackWaypoint.Cast(waypoint);
		if (attack)
			return attack.IsReplaced();

		return false;
	}

	protected static void MarkReplaced(AIWaypoint waypoint)
	{
		KK_ClearBuildingWaypoint clear =
			KK_ClearBuildingWaypoint.Cast(waypoint);
		if (clear)
		{
			clear.MarkReplaced();
			return;
		}

		KK_GarrisonBuildingWaypoint garrison =
			KK_GarrisonBuildingWaypoint.Cast(waypoint);
		if (garrison)
		{
			garrison.MarkReplaced();
			return;
		}

		KK_AttackWaypoint attack = KK_AttackWaypoint.Cast(waypoint);
		if (attack)
			attack.MarkReplaced();
	}

	// A radial command and a Game Master placement both add a waypoint.
	// A move does too. That is a new order, so the attack, clear, or
	// garrison already running has to end. Soldiers still spawning
	// restart the same waypoint instead, and that path does not come
	// through here.
	static void RetirePreviousBuildingOrders(
		notnull SCR_AIGroup group,
		AIWaypoint incoming)
	{
		array<AIWaypoint> waypoints = {};
		group.GetWaypoints(waypoints);

		foreach (AIWaypoint waypoint : waypoints)
		{
			if (
				!waypoint ||
				waypoint == incoming ||
				!IsBuildingOrder(waypoint) ||
				IsReplacedOrder(waypoint)
			)
			{
				continue;
			}

			MarkReplaced(waypoint);

			if (SCR_BaseGameMode.KK_LogEnabled())
				Print("KK: Previous order replaced by a new one");

			s_iRetiring++;
			group.CompleteWaypoint(waypoint);
			s_iRetiring--;
		}
	}
}

modded class SCR_AIGroup
{
	protected bool m_bKK_OrderFillScheduled;
	protected bool m_bKK_OrdersArmed;

	override void OnWaypointAdded(AIWaypoint wp)
	{
		super.OnWaypointAdded(wp);

		// Waypoints already on the group when it comes up are one queue.
		// A waypoint added after that, from the radial or a plain editor
		// click, is a new order and replaces the attack, clear, or
		// garrison already running. Left Ctrl+click is a queue add, and
		// the orders already on the group stay.
		if (!m_bKK_OrdersArmed)
		{
			if (!m_bKK_OrderFillScheduled && GetGame())
			{
				m_bKK_OrderFillScheduled = true;
				GetGame().GetCallqueue().CallLater(ArmBuildingOrders, 0, false);
			}
			return;
		}

		if (KK_CQBOrders.IsEditorQueuePlace())
			return;

		KK_CQBOrders.RetirePreviousBuildingOrders(this, wp);
	}

	protected void ArmBuildingOrders()
	{
		m_bKK_OrdersArmed = true;
	}
}

modded class SCR_EditableWaypointComponent
{
	override SCR_EditableEntityComponent EOnEditorPlace(
		out SCR_EditableEntityComponent parent,
		SCR_EditableEntityComponent recipient,
		EEditorPlacingFlags flags,
		bool isQueue,
		int playerID = 0)
	{
		KK_CQBOrders.SetEditorQueuePlace(isQueue);
		SCR_EditableEntityComponent placed = super.EOnEditorPlace(
			parent,
			recipient,
			flags,
			isQueue,
			playerID
		);
		KK_CQBOrders.SetEditorQueuePlace(false);
		return placed;
	}
}
