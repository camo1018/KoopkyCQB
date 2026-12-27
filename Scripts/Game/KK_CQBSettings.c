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

	[Attribute("1.25", UIWidgets.EditBox, "Sample deduplication distance (m)", category: "Koopky CQB/Interior")]
	protected float m_fKK_DeduplicateDistance;

	[Attribute("4", UIWidgets.EditBox, "Room-like cluster radius (m)", category: "Koopky CQB/Interior")]
	protected float m_fKK_ClusterRadius;

	[Attribute("0", UIWidgets.CheckBox, "Drop interior points that are not walk-connected to the squad, including upper floors", category: "Koopky CQB/Interior")]
	protected bool m_bKK_FilterUnreachableIslands;

	[Attribute("1", UIWidgets.CheckBox, "Drop points on grass, dirt, and other open ground. Floors, balconies, and roofs stay.", category: "Koopky CQB/Interior")]
	protected bool m_bKK_FilterBuildingSurfaces;

	[Attribute("1", UIWidgets.CheckBox, "Garrison after the last clear", category: "Koopky CQB/Clear")]
	protected bool m_bKK_GarrisonAfterClear;

	[Attribute("1", UIWidgets.CheckBox, "A player squad starts the clear on the floor and side where the order was placed", category: "Koopky CQB/Clear")]
	protected bool m_bKK_StartFromOrder;

	[Attribute("3", UIWidgets.ComboBox, "How the squad splits up while clearing", "", ParamEnumArray.FromEnum(KK_EClearSpareMode))]
	protected KK_EClearSpareMode m_eKK_ClearSpareMode;

	[Attribute("75", UIWidgets.EditBox, "Building search radius (m)", category: "Koopky CQB/Clear")]
	protected float m_fKK_ClearSearchRadius;

	[Attribute("1", UIWidgets.EditBox, "Distance considered visited (m)", category: "Koopky CQB/Clear")]
	protected float m_fKK_ClearArrivalRadius;

	[Attribute("8", UIWidgets.EditBox, "Distance at which seeing a point counts as visited (m)", category: "Koopky CQB/Clear")]
	protected float m_fKK_SightVisitRange;

	[Attribute("0.5", UIWidgets.EditBox, "Height above a clear point the sight trace aims at (m)", category: "Koopky CQB/Clear")]
	protected float m_fKK_SightAimHeight;

	[Attribute("0.25", UIWidgets.EditBox, "Time before a blocked line of sight to the same point is traced again (s)", category: "Koopky CQB/Clear")]
	protected float m_fKK_SightRetry;

	[Attribute("1", UIWidgets.CheckBox, "Leave a clear point as soon as the sight check marks it done", category: "Koopky CQB/Clear")]
	protected bool m_bKK_StopWhenSeen;

	[Attribute("45", UIWidgets.EditBox, "Movement timeout (s)", category: "Koopky CQB/Clear")]
	protected float m_fKK_ClearMovementTimeout;

	[Attribute("3", UIWidgets.EditBox, "Fail if standing still with no progress this long (s)", category: "Koopky CQB/Clear")]
	protected float m_fKK_ClearStuckTimeout;

	[Attribute("1", UIWidgets.EditBox, "Attempts before a target is unreachable", category: "Koopky CQB/Clear")]
	protected int m_iKK_ClearMaximumRetries;

	[Attribute("1", UIWidgets.EditBox, "Times to retry held nodes after the rest are done", category: "Koopky CQB/Clear")]
	protected int m_iKK_ClearDeferRetries;

	[Attribute("1", UIWidgets.CheckBox, "If one node in a room is unreachable, fail the rest of that room", category: "Koopky CQB/Clear")]
	protected bool m_bKK_ClearFailCluster;

	[Attribute("75", UIWidgets.EditBox, "Building search radius (m)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_GarrisonSearchRadius;

	[Attribute("2.5", UIWidgets.EditBox, "Distance considered arrived (m)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_GarrisonArrivalRadius;

	[Attribute("5", UIWidgets.EditBox, "Allowed combat reposition radius (m)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_HoldRadius;

	[Attribute("1", UIWidgets.EditBox, "Hold radius for a placed window, door, or post (m)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_AuthoredHoldRadius;

	[Attribute("3", UIWidgets.EditBox, "Time between hold corrections (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_ReassignmentInterval;

	[Attribute("20", UIWidgets.EditBox, "Minimum time at a post before rotating (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_RotateIntervalMin;

	[Attribute("60", UIWidgets.EditBox, "Maximum time at a post before rotating (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_RotateIntervalMax;

	[Attribute("1", UIWidgets.CheckBox, "Rotate to another post even while in combat", category: "Koopky CQB/Garrison")]
	protected bool m_bKK_RotateDuringCombat;

	[Attribute("45", UIWidgets.EditBox, "Movement timeout (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_GarrisonMovementTimeout;

	[Attribute("3", UIWidgets.EditBox, "Fail if standing still with no progress this long (s)", category: "Koopky CQB/Garrison")]
	protected float m_fKK_GarrisonStuckTimeout;

	[Attribute("1", UIWidgets.EditBox, "Attempts before a hold is unreachable", category: "Koopky CQB/Garrison")]
	protected int m_iKK_GarrisonMaximumRetries;

	[Attribute("1", UIWidgets.CheckBox, "If one node in a room is unreachable, fail the rest of that room", category: "Koopky CQB/Garrison")]
	protected bool m_bKK_GarrisonFailCluster;

	[Attribute("0", UIWidgets.CheckBox, "Mark doors and windows and prefer those posts.", category: "Koopky CQB/Garrison")]
	protected bool m_bKK_ClassifyOpenings;

	[Attribute("12", UIWidgets.EditBox, "Distance between attack pair lanes (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackLaneOffset;

	[Attribute("20", UIWidgets.EditBox, "Distance of one attack step (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackStepLength;

	[Attribute("40", UIWidgets.EditBox, "How far a pair that is not engaging may get ahead of a pair that is, along the push (m). A value shorter than one step is raised to one step, so a bound can finish.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackPairGap;

	[Attribute("2", UIWidgets.EditBox, "Seconds a pair waits after it stops engaging before it moves again. 0 moves as soon as the fight ends.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackPairResume;

	[Attribute("2", UIWidgets.EditBox, "Seconds a pair holds after a step. Advance scans. Take cover lets the normal attack shoot. One pair and several pairs use the same pause. 0 goes straight on.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackPause;

	[Attribute("2", UIWidgets.EditBox, "Take cover: seconds after one fighter in the moving pair has stopped before the holding pair bounds, if the others have not arrived. Men who are down are not counted. 0 waits until every fighter who can still fight has arrived.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverHandoff;

	[Attribute("1", UIWidgets.CheckBox, "Allow AI on attack waypoints to engage more quickly than what vanilla AI allows by skipping enemy confirmation stage when a target is first spotted.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngage;

	[Attribute("1", UIWidgets.CheckBox, "If enabled, a nearby man leaves an attack push to treat a teammate who is down or cannot treat himself. They take heal cover together, wait for each other, and treat once they meet. The cover run can fight through. Everyone else keeps moving. With another waypoint queued, the squad waits at the point until those men catch up and the squad has treated what it can.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackMedic;

	[Attribute("0", UIWidgets.ComboBox, "Off draws nothing. Basic is the pace, the pair, and why his feet are doing what they are doing. Verbose adds the step distance, speed, how long he has stood, and the locks that can hold him after a fight.", "", ParamEnumArray.FromEnum(KK_EAttackDebug), category: "Koopky CQB/Attack")]
	protected KK_EAttackDebug m_eKK_AttackDebug;

	[Attribute("2", UIWidgets.EditBox, "Upon first contact with an enemy, engaging unit will stop to engage the target for this many seconds before handing off the movement to base AI.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackEngageInitial;

	[Attribute("6", UIWidgets.EditBox, "Number of seconds that must pass before repeat engagement kicks in.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackEngageInterval;

	[Attribute("2", UIWidgets.EditBox, "Seconds the engaging unit will stop to engage the target before handing off the movement to base AI.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackEngageRepeat;

	[Attribute("9", UIWidgets.EditBox, "Meters. An enemy this close stops a cover sprint and the advance, and the soldier plants to shoot. 0 never stops for range.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackCloseRange;

	[Attribute("6", UIWidgets.EditBox, "Seconds after leaving cover on lost contact where re-acquiring contact plants and shoots first instead of immediately sprinting back to cover. 0 always sprints to cover.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverRecontactShoot;

	[Attribute("1.2", UIWidgets.EditBox, "Seconds the designated man in a pair shoots in the open after contact before he runs for cover. 0 sends him to cover immediately.", category: "Koopky CQB/Attack")]
	protected float m_fKK_ReturnFire;

	[Attribute("2.75", UIWidgets.EditBox, "Meters from the cover spot where the soldier drops out of sprint to raise his rifle and can settle into cover.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverStick;

	[Attribute("60", UIWidgets.EditBox, "Meters. During combat on an attack waypoint, when the nearest known enemy is at least this far away, the soldier sprints to cover. 0 disables dynamic combat speed.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackSprintRange;

	[Attribute("20", UIWidgets.EditBox, "Meters. During combat on an attack waypoint, when the nearest known enemy is within this range (outside close range), the soldier walks with weapon raised. Between this and sprint range, he jogs with weapon raised. 0 disables walking.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackWalkRange;

	[Attribute("5", UIWidgets.EditBox, "Meters. During combat on an attack waypoint, if no solid cover is within this radius and the soldier is still moving to his destination, he sprints regardless of enemy distance. 0 disables open-ground sprint.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackOpenCoverRadius;

	[Attribute("1", UIWidgets.CheckBox, "Attack engage - trigger - heard shot. Fire at a man he heard shoot, or at the place the shot came from, when he cannot see the shooter.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageHeardShot;

	[Attribute("1", UIWidgets.CheckBox, "Attack engage - trigger - suspected. Fire at a contact that is not yet confirmed: an enemy or detection he is not sure of.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageSuspected;

	[Attribute("1", UIWidgets.CheckBox, "Attack engage - trigger - threatening. Fire at an unknown shape that is shooting or just was. A quiet unknown shape is ignored either way.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageThreatening;

	[Attribute("1", UIWidgets.CheckBox, "Attack engage - trigger - hit me. A hidden man can still be shot when one of his bullets has already hit this soldier.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageReturnHit;

	[Attribute("1", UIWidgets.CheckBox, "Attack engage - trigger - hit squadmate. A hidden man can still be shot when one of his bullets has already hit a squadmate near this soldier.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageHitMate;

	[Attribute("1", UIWidgets.CheckBox, "Attack engage - trigger - shot impact. A hidden man can still be shot when one of his rounds strikes within the impact radius of this soldier.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageShotImpact;

	[Attribute("1", UIWidgets.CheckBox, "Attack engage - trigger - heard path. A hidden man can still be shot when one of five rays from the muzzle of a shot he was heard firing reaches this soldier.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackEngageHeardPath;

	[Attribute("8", UIWidgets.EditBox, "Seconds an attack soldier keeps firing at a place he heard a shot and cannot see. Another shot starts the time over. 0 forgets the shot immediately.", category: "Koopky CQB/Attack")]
	protected float m_fKK_HeardShot;

	[Attribute("8", UIWidgets.EditBox, "Distance to the point that finishes an attack (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackArrivalRadius;

	[Attribute("40", UIWidgets.EditBox, "Distance from the point before a soldier is walked back into cover (m)", category: "Koopky CQB/Attack")]
	protected float m_fKK_TakeCoverReturn;

	[Attribute("12", UIWidgets.EditBox, "Take cover: seconds a soldier stays in one cover at the point before he moves to the next. 0 stays in the first cover.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverRotate;

	[Attribute("25", UIWidgets.EditBox, "Take cover: how far from the point a soldier looks for cover (m). He runs to that spot, including a man who gets there before the others.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverRadius;

	[Attribute("6", UIWidgets.EditBox, "Take cover: how far a soldier must move from the cover he leaves when he rotates (m). 0 lets him pick the same spot again.", category: "Koopky CQB/Attack")]
	protected float m_fKK_CoverRotateGap;

	[Attribute("0", UIWidgets.ComboBox, "Situation: in weak cover he looks for a better building or tall object nearby, including off to the side. The waypoint does not steer that choice. Destination: he takes that better spot only when it is closer to the waypoint. A better building behind him is ignored.", "", ParamEnumArray.FromEnum(KK_ECoverSeek), category: "Koopky CQB/Attack")]
	protected KK_ECoverSeek m_eKK_CoverSeek;

	[Attribute("0", UIWidgets.CheckBox, "On contact, pairs that are not engaging fan out and step toward the known enemy, from cover to cover. Pairs that are engaging stay and fight. Off keeps the push on the waypoint line.", category: "Koopky CQB/Attack")]
	protected bool m_bKK_AttackContactManeuver;

	[Attribute("18", UIWidgets.EditBox, "Contact maneuver: how far each pair spreads from the push (m). A pair already wider than this keeps its lane.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackContactFlank;

	[Attribute("40", UIWidgets.EditBox, "Contact maneuver: how far the squad may leave the push line to reach the enemy (m).", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackContactLeash;

	[Attribute("8", UIWidgets.EditBox, "Contact maneuver: seconds the squad keeps steering on the last place an enemy was known after sight is lost. 0 steers only while someone can see him.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackContactMemory;

	[Attribute("6", UIWidgets.EditBox, "Contact maneuver: how far apart two men must take cover (m). 0 lets them share a spot.", category: "Koopky CQB/Attack")]
	protected float m_fKK_AttackContactSpread;

	[Attribute("1", UIWidgets.CheckBox, "While clearing, garrisoning, or on an attack waypoint, suppression does not slow recognition and the first shot does not wait. An attack recognizes much faster than alerted for the whole order, and its first shot does not wait.", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SharpCombat;

	[Attribute("1", UIWidgets.CheckBox, "While clearing or garrisoning, shoot the nearest enemy he can see instead of staying on one target", category: "Koopky CQB/Combat")]
	protected bool m_bKK_RoomCombat;

	[Attribute("50", UIWidgets.EditBox, "Meters within which a clearing or garrison soldier plants and the room gun shoots. On a garrison, past this the normal attack aims and fires, and snap aim stays off. A clear ignores anyone past this. Attack waypoints are not affected. 0 does not plant or shoot on sight.", category: "Koopky CQB/Combat")]
	protected float m_fKK_RoomCombatRange;

	[Attribute("150", UIWidgets.EditBox, "Milliseconds from a clear sight to the shot, while clearing or garrisoning. 0 fires on the next check. From 0 to 2000.", category: "Koopky CQB/Combat")]
	protected float m_fKK_ShotDelay;

	[Attribute("1", UIWidgets.CheckBox, "Shot delay scales by skill. A noob waits four times the delay, a rookie twice, a veteran half, an expert a quarter, and a cylon does not wait. Off uses the delay for every skill.", category: "Koopky CQB/Combat")]
	protected bool m_bKK_ShotDelaySkill;

	[Attribute("0", UIWidgets.CheckBox, "After a clear ray, he still has to pick the man out. He sees him when the man is lit enough for how concealed he is. Crouching, lying down, holding still, and foliage raise that. Moving lowers it. The ray length does not change. Off, a clear ray is enough.", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SightConditions;

	[Attribute("0", UIWidgets.CheckBox, "Experimental. While he is aiming at a man, snap his heading and weapon aim onto that point instead of turning at the normal rate.", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SnapAim;

	[Attribute("1", UIWidgets.CheckBox, "Snap aim scatters around the aim point by skill, distance, weapon, and light. Off puts the snap on the point itself.", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SnapAimError;

	[Attribute("0", UIWidgets.ComboBox, "Where the rifle aims. Chest, then head uses the upper chest, and the head when the chest is behind cover. Head, then chest does the reverse. Chest and Head stay on that point. Random picks one of those two for each man, keeps it, and uses the other when that point is behind cover.", "", ParamEnumArray.FromEnum(KK_EAimMode))]
	protected KK_EAimMode m_eKK_AimMode;

	[Attribute("1", UIWidgets.EditBox, "Seconds he keeps shooting a man who has taken none of his damage. Then he moves. 0 moves as soon as he starts the shot.", category: "Koopky CQB/Combat")]
	protected float m_fKK_BarrelStuck;

	[Attribute("2", UIWidgets.EditBox, "Seconds he keeps moving after a stretch with no damage on the man before he will plant and shoot from the next spot.", category: "Koopky CQB/Combat")]
	protected float m_fKK_BarrelCool;

	[Attribute("2", UIWidgets.EditBox, "Seconds the rifle stays on the last place a man was seen after the sight line breaks, while clearing or garrisoning. 0 looks back along the route immediately.", category: "Koopky CQB/Combat")]
	protected float m_fKK_LostContactLook;

	[Attribute("75", UIWidgets.EditBox, "How often a clearing or garrison soldier inside a building checks for a shot (ms). 50 to 100.", category: "Koopky CQB/Combat")]
	protected float m_fKK_ShotInterval;

	[Attribute("2", UIWidgets.EditBox, "Soldiers checked for a shot in one frame. 0 checks everyone who is due, which is the old single wake.", category: "Koopky CQB/Combat")]
	protected float m_fKK_ShotMenPerTick;

	[Attribute("30", UIWidgets.EditBox, "Top off once the loaded magazine is under this percent, after the enemy has stayed out of sight. An empty gun still reloads immediately.", category: "Koopky CQB/Combat")]
	protected float m_fKK_ReloadRemainder;

	[Attribute("8", UIWidgets.EditBox, "Seconds the enemy must stay out of sight before a partial magazine is topped off. An empty gun still reloads immediately. 0 tops off as soon as sight is lost.", category: "Koopky CQB/Combat")]
	protected float m_fKK_OutOfSight;

	[Attribute("8", UIWidgets.EditBox, "Seconds a soldier on a clear, garrison, or attack keeps fighting after a hit before he tries to heal. Another hit starts the wait over. 0 lets him heal at once. A man who is down still gets a medic immediately.", category: "Koopky CQB/Combat")]
	protected float m_fKK_HealAfterHit;

	[Attribute("0", UIWidgets.EditBox, "In combat, bandage or use morphine once blood is at or below this percent remaining, or the wound is already serious. 0 uses the game's own blood-loss line. Out of combat he still treats a light wound at once. 100 treats any blood loss in combat.", category: "Koopky CQB/Combat")]
	protected float m_fKK_CombatHealBlood;

	[Attribute("1", UIWidgets.CheckBox, "Under threat, start the reload and run to the cluster node farthest from the threat. He still goes if the way there crosses the threat. A squadmate or a short step is used when the building has no node. Off reloads in place.", category: "Koopky CQB/Combat")]
	protected bool m_bKK_ReloadCover;

	[Attribute("0", UIWidgets.CheckBox, "Experimental. With Run while reloading on, an empty gun with the target still visible sprints to the hidden node farthest from the threat, then reloads. Off starts the reload immediately and runs to that node.", category: "Koopky CQB/Combat")]
	protected bool m_bKK_ReloadSprint;

	[Attribute("1", UIWidgets.CheckBox, "When the primary has no rounds and no magazine, switch to another loaded gun and keep the order. When no gun has ammo, leave the order until gun ammo has been back for the return delay. Grenades do not count. Off keeps him on the order with the rifle down.", category: "Koopky CQB/Combat")]
	protected bool m_bKK_SidearmThenRelease;

	[Attribute("10", UIWidgets.EditBox, "Seconds to leave a soldier on the normal AI after gun ammo returns, so a rearm can keep handing him magazines. 0 puts him back on the next check. The clear or garrison has to still be active.", category: "Koopky CQB/Combat")]
	protected float m_fKK_RearmReturn;

	[Attribute("1", UIWidgets.EditBox, "Recognition speed while clearing, garrisoning, or attacking (×). 1 is normal.", category: "Koopky CQB/Combat")]
	protected float m_fKK_PerceptionFactor;

	[Attribute("1", UIWidgets.CheckBox, "Open a closed door ahead. Step back only when it swings outward", category: "Koopky CQB/Combat")]
	protected bool m_bKK_OpenDoors;

	[Attribute("0", UIWidgets.ComboBox, "AI navigation improvements", "Off leaves movement alone. Make Way yields. Pass-through drops character collision only while blocked.", ParamEnumArray.FromEnum(KK_ENavMode))]
	protected KK_ENavMode m_eKK_NavMode;

	[Attribute("0", UIWidgets.CheckBox, "While clearing or garrisoning, squad members pass through other characters. Doors stay solid", category: "Koopky CQB/Combat")]
	protected bool m_bKK_IgnoreSquadCollision;

	[Attribute("2", UIWidgets.EditBox, "How far ahead a door is searched (m)", category: "Koopky CQB/Combat")]
	protected float m_fKK_DoorReach;

	[Attribute("0.2", UIWidgets.EditBox, "Time before another door search (s)", category: "Koopky CQB/Combat")]
	protected float m_fKK_DoorSearchInterval;

	[Attribute("0.4", UIWidgets.EditBox, "Distance moved before another door search (m)", category: "Koopky CQB/Combat")]
	protected float m_fKK_DoorSearchDistance;

	[Attribute("0", UIWidgets.CheckBox, "Draw interior points for the latest clear or garrison order", category: "Koopky CQB/Debug")]
	protected bool m_bKK_DebugDraw;

	[Attribute("0", UIWidgets.CheckBox, "Write KK log lines. Off skips those calls.", category: "Koopky CQB/Debug")]
	protected bool m_bKK_DebugLog;

	[Attribute("0", UIWidgets.CheckBox, "Once a second, log how long the CQB fight and snap aim took. Off skips those timings.", category: "Koopky CQB/Debug")]
	protected bool m_bKK_PerformanceLog;

	[Attribute("0", UIWidgets.CheckBox, "Show the waypoint authoring page on the commanding radial", category: "Koopky CQB/Debug")]
	protected bool m_bKK_WaypointAuthoring;

	[Attribute("20", UIWidgets.EditBox, "Times to wait for navmesh tiles while locking a building", category: "Koopky CQB/Debug")]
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

		return mode.KK_GetNavMode() == KK_ENavMode.PASS_THROUGH;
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
