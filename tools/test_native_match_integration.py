#!/usr/bin/env python3
"""Static integration contract for the native 11v11 friendly-match path.

This verifies that canonical match data, Java selection, JNI stadium setup,
OpenGL rendering, controls, and existing basic match phases remain connected.
It is not a substitute for an on-device gameplay test.
"""
import json
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DATA = ROOT / "data"
JAVA = ROOT / "native-android/app/src/main/java/com/nova/futbolnova"
CPP = ROOT / "native-android/app/src/main/cpp/native_engine.cpp"


def require(condition, message):
    if not condition:
        raise SystemExit(f"FAIL: {message}")


manifest = json.loads((DATA / "native_runtime_manifest.json").read_text(encoding="utf-8"))
clubs_data = json.loads((DATA / "original_clubs_2026.json").read_text(encoding="utf-8"))
rosters_data = json.loads((DATA / "players/nova_original_club_rosters_2026.json").read_text(encoding="utf-8"))
clubs = {c["runtime_club_id"]: c for c in clubs_data["clubs"]}
rosters = {r["club_id"]: r for r in rosters_data["rosters"]}
defaults = manifest["default_friendly_match"]
attribute_contract = manifest.get("attribute_contract", {})
goalkeeper_keys = ("dive", "hand", "kick", "ref", "gkspd", "gkpos")
require(tuple(attribute_contract.get("goalkeeper_keys", [])) == goalkeeper_keys,
        "runtime manifest must define the six goalkeeper attribute keys in canonical order")
require(attribute_contract.get("range") == {"minimum": 0, "maximum": 99},
        "runtime manifest must define the canonical 0..99 player attribute range")

require(defaults["home_team_id"] == "FN-NOVA-C35", "Nova C35 must be the default home club")
require(defaults["away_team_id"] == "FN-NOVA-RDA", "FC Río de Argenti must be the default away club")
require(defaults["home_team_id"] != defaults["away_team_id"], "home and away clubs must differ")
for team_id in (defaults["home_team_id"], defaults["away_team_id"]):
    require(team_id in rosters, f"{team_id} must have a loaded exhibition roster")
    players = rosters[team_id]["players"]
    ids = [p["id"] for p in players]
    require(len(players) == 22 and len(set(ids)) == 22, f"{team_id} must have 22 unique players")

home_stadium = clubs[defaults["home_team_id"]]["stadium"]
require(defaults["home_stadium_id"] == home_stadium["id"], "manifest home stadium ID must match Nova C35")
require(defaults["home_stadium_name"] == home_stadium["name"] == "Estadio del Fénix",
        "Nova C35 must automatically select Estadio del Fénix")
for key in ("seating", "accent", "roof", "secondary_accent"):
    require(home_stadium.get(key, "").startswith("#"), f"stadium palette {key} must be a hex color")

repository = (JAVA / "CanonicalDataRepository.java").read_text(encoding="utf-8")
activity = (JAVA / "MainActivity.java").read_text(encoding="utf-8")
engine = CPP.read_text(encoding="utf-8")
restart_policy = (ROOT / "native-android/app/src/main/cpp/MatchRestartPolicy.h").read_text(encoding="utf-8")

require("originalClubsById.put(id,club)" in repository, "original club metadata must be indexed by stable ID")
require("stadiumSeatingColor" in repository and "stadiumRoofColor" in repository,
        "team records must carry their stadium palette")
require("homeTeam.stadiumName" in activity, "pre-match UI must display the selected home stadium")

require("beginRestart(int type,int team,float x,float z)" in engine and "void updateRestart(float dt)" in engine,
        "native engine must implement a timed restart state")
require("futbolnova::decideGoalLineRestart(lastTouchTeam,defendingTeam)" in engine,
        "goal-line restart must use the tested corner/goal-kick decision policy")
require("futbolnova::decideThrowIn(lastTouchTeam)" in engine,
        "sideline exit must use the tested throw-in decision policy")
require("isOffsideAtPass" in restart_policy and "decideOffsideRestart" in restart_policy,
        "restart policy must detect offside and award an indirect free kick")
require("isOffsideAtPass" in engine and "decideOffsideRestart" in engine,
        "offside must be enforced at the moment an AI or user pass is played")
require("offsideCandidate==i" in engine and "offsideCandidate=target" in engine,
        "offside must be called only when the flagged receiver becomes involved in play")
require("importedPlayer.materials" in engine and "teamKitShorts" in engine,
        "imported human characters must preserve body materials and apply per-team kit colors")
require('fallbackKeys[]={"idle","stand","walk","run"}' in engine,
        "missing football-specific animation clips must fall back to locomotion instead of a random celebration clip")

require((ROOT / "native-android/app/src/main/assets/players/nova_humanoid.glb").is_file(),
        "a real licensed humanoid GLB must be bundled for offline Android play")
require("CC0 1.0" in (ROOT / "native-android/app/src/main/assets/players/THIRD_PARTY_ASSET_CREDITS.md").read_text(encoding="utf-8"),
        "bundled player asset must carry its source and license record")

require("indirectFreeKickPending" in engine and "indirectFreeKickKicker" in engine,
        "offside indirect free kicks must require a second player touch before a goal can count")
require("decideIndirectFreeKickGoal" in restart_policy and "decideIndirectFreeKickGoal" in engine,
        "a direct goal from an indirect free kick must become a goal kick or corner as appropriate")


require((ROOT / "native-android/app/src/main/cpp/MatchRestartPolicy.h").is_file() and
        (ROOT / "tools/test_match_restart_policy.cpp").is_file(),
        "restart policy header and host C++ regression test must exist")
require("if(restartType==0)matchSeconds+=futbolnova::FixedStepClock::stepSeconds;" in engine,
        "match clock must stop while a restart is being prepared")
require("nativeGetRestartType" in activity and "nativeGetRestartType" in engine,
        "restart state must be exposed through JNI")
for label in ("SAQUE DE BANDA","CÓRNER","SAQUE DE META","FUERA DE JUEGO · TIRO LIBRE INDIRECTO"):
    require(label in activity, f"scoreboard must identify restart: {label}")


history_store = (JAVA / "MatchHistoryStore.java").read_text(encoding="utf-8")
require("SharedPreferences" in history_store and "MAX_RESULTS = 50" in history_store,
        "completed friendly history must persist offline with a bounded history size")
require("recordFinalResult(" in history_store and "getRecent(int limit)" in history_store,
        "offline match history must support saving final results and reading recent entries")
require("saveFinalMatchResult();" in activity and "matchHistory.recordFinalResult(" in activity,
        "full-time must save the completed match result exactly once")
require("matchHistory.getRecent(5)" in activity and "HISTORIAL DE AMISTOSOS" in activity,
        "home screen must show recent offline friendly results")
require("currentMatchSaved=false;" in activity,
        "each new match must be eligible for one final result record")



statistics_header = ROOT / "native-android/app/src/main/cpp/MatchStatistics.h"
statistics_test = ROOT / "tools/test_match_statistics.cpp"
require(statistics_header.is_file() and statistics_test.is_file(),
        "native match statistics accumulator and host regression test must exist")
require("recordShot(" in engine and "recordPassAttempt(" in engine and "recordSave(" in engine,
        "native gameplay events must update shots, pass attempts and goalkeeper saves")
require("nativeGetMatchStat" in engine and "nativeGetMatchStat" in activity,
        "team statistics must be exposed from C++ to Java through JNI")
require("statisticsSnapshot()" in activity and '"statistics"' in (JAVA / "MatchHistoryStore.java").read_text(encoding="utf-8"),
        "final match statistics must be persisted with the offline match history")
require("statisticsSummary()" in activity and 'savedHome.optInt("shots",0)' in activity,
        "match statistics must appear at halftime/fulltime and in recent match history")


require("TeamSelectionPolicy.excludingId(" in activity,
        "pre-match UI must use the unit-tested team selection policy")
require((ROOT / "native-android/app/src/test/java/com/nova/futbolnova/TeamSelectionPolicyTest.java").is_file(),
        "JVM unit tests for distinct team selection must be present")
require("List<CanonicalDataRepository.Team> candidates" in activity,
        "team picker must build a verified candidate list")
require("TeamSelectionPolicy.excludingId(" in activity,
        "team picker must exclude the team already selected on the opposite side")
require("CanonicalDataRepository.Team selected=candidates.get(which)" in activity,
        "team picker must apply the selected filtered candidate, not an unfiltered index")

require("private boolean userPausedMatch=false;" in activity and "private boolean lifecyclePausedMatch=false;" in activity,
        "Android activity must distinguish user pause from lifecycle pause")
require("if(matchRunning){" in activity and "lifecyclePausedMatch=true;" in activity and "nativePause(true);" in activity,
        "leaving the foreground must pause the native simulation")
require("MatchLifecyclePolicy.shouldResume(phase,userPausedMatch)" in activity,
        "resume must respect both match phase and the user's manual pause")
require("private void resumeMatchIfAllowed()" in activity and "if(!lifecyclePausedMatch&&MatchLifecyclePolicy.shouldResume(nativeGetMatchPhase(),userPausedMatch))" in activity,
        "pause dialog dismissal must not resume a match while the app remains in background")
require("setOnCancelListener(d->{userPausedMatch=false;resumeMatchIfAllowed();})" in activity,
        "cancelling the pause dialog must pass through the lifecycle resume guard")
require("if(scoreRefresh!=null)matchUiHandler.removeCallbacks(scoreRefresh);" in activity,
        "scoreboard polling must stop while the activity is backgrounded")
require((ROOT / "native-android/app/src/main/java/com/nova/futbolnova/MatchLifecyclePolicy.java").is_file(),
        "phase-aware lifecycle policy must exist")
require("halftimeAndFulltimeRemainPaused" in (ROOT / "native-android/app/src/test/java/com/nova/futbolnova/TeamSelectionPolicyTest.java").read_text(encoding="utf-8"),
        "JVM tests must cover halftime and fulltime pause states")

require("kitShirtColor" in repository and "kitAccentColor" in repository and "kitGoalkeeperColor" in repository,
        "canonical club identity and kit data must be converted into team kit palette values")
require("parseColorToken(" in repository and "case \"deep_navy\"" in repository and "case \"river_blue\"" in repository,
        "known NOVA kit color tokens must map to stable native colors")
require("nativeSetTeamKit(0,homeTeam.kitShirtColor" in activity and "nativeSetTeamKit(1,awayTeam.kitShirtColor" in activity,
        "home and away kit palettes must be sent independently through JNI")
require("Java_com_nova_futbolnova_MainActivity_nativeSetTeamKit" in engine and "teamKitShirt" in engine and "teamKitKeeper" in engine,
        "native renderer must retain per-team shirt and goalkeeper colors")
require("V3 chestBand=playerLocalPoint(" in engine and "V3 crest=playerLocalPoint(" in engine,
        "player kit renderer must show chest trim and crest details")
require("drawLimb(p,yaw,knee,ankle,.073f,socks.x,socks.y,socks.z)" in engine,
        "player socks must use the canonical team kit palette")
require("nativeSetStadiumTheme(homeTeam.stadiumSeatingColor" in activity,
        "selected home stadium palette must be passed to the native renderer")
require("Java_com_nova_futbolnova_MainActivity_nativeSetStadiumTheme" in engine, "native stadium theme JNI entry point is required")
for render in ("draw(standMesh", "draw(roofMesh", "draw(stadiumAccentMesh", "stadiumSecondaryColor"):
    require(render in engine, f"OpenGL renderer must use stadium component: {render}")

require("data.applyTeam(0,homeTeam)" in activity and "data.applyTeam(11,awayTeam)" in activity,
        "both verified 11-player sides must be applied to native player slots")
require('customPlayersById.get(p.optString("id",""))' in repository,
        "custom profiles must override roster data by stable player ID")
require('attribute(JSONArray values,String key' in repository and 'nativeAttributeKeys.indexOf(key)' in repository,
        "Java must resolve player attributes by canonical JSON keys, not positional magic numbers")
goalkeeper_keys = ("dive", "hand", "kick", "ref", "gkspd", "gkpos")
for key in goalkeeper_keys:
    require(f'attribute(values,"{key}",25)' in repository,
            f"Java profile mapping must load goalkeeper attribute {key}")
for parameter in ("goalkeeperDiving", "goalkeeperHandling", "goalkeeperKicking",
                  "goalkeeperReflexes", "goalkeeperSpeed", "goalkeeperPositioning"):
    require(parameter in activity and parameter in engine,
            f"JNI/C++ player profile contract missing {parameter}")
for native_stat in ("playerGoalkeeperDiving", "playerGoalkeeperHandling",
                    "playerGoalkeeperKicking", "playerGoalkeeperReflexes",
                    "playerGoalkeeperSpeed", "playerGoalkeeperPositioning"):
    require(native_stat in engine, f"native goalkeeper simulation does not use {native_stat}")
require("reactionWindow" in engine and "diveReach" in engine,
        "goalkeeper reflexes and diving must affect keeper reactions")
require("clearanceMinimum" in engine and "handling" in engine,
        "goalkeeper kicking and handling must affect keeper parry/clearance")
require("broadcastCameraEye" in engine and "broadcastCameraFocus" in engine,
        "3D friendly match must use a dedicated broadcast camera state")
require("V3 desiredEye{target.x-52.0f,28.0f,target.z+12.0f}" in engine,
        "broadcast camera must be elevated at the sideline rather than attached behind the controlled player")
require("1.0f-std::exp(-frameDt*2.6f)" in engine and "broadcastCameraReady=false" in engine,
        "broadcast camera must smooth tracking and reset cleanly when a new match initializes")
require("lookAt(broadcastCameraEye,broadcastCameraFocus" in engine,
        "OpenGL view matrix must use the smoothed broadcast camera")
require("Mesh makeTorsoMesh()" in engine and "Mesh makeShortsMesh()" in engine and "makeBodyMesh(" in engine,
        "human player body must use custom low-poly torso and shorts meshes, not a single sphere silhouette")
require("torsoMesh=makeTorsoMesh();shortsMesh=makeShortsMesh();" in engine,
        "custom humanoid body meshes must be initialized before match rendering")
require("modelBetween(V3 a,V3 b,float radius)" in engine and "playerLocalPoint(" in engine,
        "native players must use articulated joint-to-joint limb transforms")
require("drawLimb(" in engine and "V3 shoulder" in engine and "V3 knee" in engine,
        "human player renderer must build articulated arms and legs from shoulder/elbow/wrist and hip/knee/ankle joints")
require("std::array<float,22> playerAnimationPhase" in engine and "std::array<float,22> playerMotion" in engine,
        "each of the 22 players must retain independent locomotion animation state")
require("playerMotion[(size_t)i]=paused?0.0f:std::clamp(speed/5.2f,0.0f,1.0f)" in engine,
        "locomotion blend must follow actual rendered player displacement and stop while paused")
require("drawPlayer(vp,players[(size_t)i],i<11,yaw,i,playerMotion[(size_t)i],playerAnimationPhase[(size_t)i])" in engine,
        "all 22 match actors must render with per-player motion and animation phase")
require("futbolnova::evaluatePlayerPose(action,motion,gait,actionProgress,celebrating)" in engine and "const float armSwing=pose.armSwing" in engine,
        "procedural gait must use the tested per-player pose policy")
require("PlayerAnimationPolicy.h" in engine and "triggerPlayerAction(closest,takeShot?futbolnova::PlayerAction::Shot:futbolnova::PlayerAction::Pass" in engine,
        "AI pass and shot events must trigger the corresponding player animation")
require("triggerPlayerAction(controlledPlayer,shoot?futbolnova::PlayerAction::Shot:futbolnova::PlayerAction::Pass" in engine,
        "controlled pass and shot events must trigger the corresponding player animation")
require("PlayerAction::Dribble" in engine and "PlayerAction::KeeperDive" in engine,
        "dribble and goalkeeper dives must trigger action-specific poses")
require((ROOT / "tools/test_player_animation_policy.cpp").is_file(),
        "locomotion and action poses must have a host C++ regression test")
require("std::array<float,22> playerFacing" in engine and "PlayerMotionPolicy.h" in engine,
        "each footballer must retain an independent facing direction")
require("playerFacing[(size_t)i]=futbolnova::facingYawFromVelocity(mx,mz,playerFacing[(size_t)i])" in engine,
        "AI footballers must turn toward their movement direction")
require("playerFacing[(size_t)controlledPlayer]=futbolnova::facingYawFromVelocity(playerX-controlledOldX,playerZ-controlledOldZ" in engine,
        "controlled footballer must turn toward joystick movement")
require("playerFacing[profile]=futbolnova::facingYawFromVelocity(ballX-players[profile].x,ballZ-players[profile].z" in engine,
        "goalkeepers must keep their body orientation toward the ball")
require("float yaw=playerFacing[(size_t)i]" in engine,
        "renderer must use each player's own facing direction, not a fixed team-wide yaw")
require("for(float &yaw:playerFacing)yaw=futbolnova::rotateFacingHalfTurn(yaw)" in engine,
        "all players must rotate their facing direction when ends change at half-time")
require((ROOT / "tools/test_player_motion_policy.cpp").is_file(),
        "player facing and half-time rotation must have a host C++ regression test")
require("FixedStepClock.h" in engine and "fixedStepClock.advance(frameDt)" in engine,
        "native match must use a bounded fixed-step simulation accumulator")
require("update(futbolnova::FixedStepClock::stepSeconds)" in engine and "maxStepsPerFrame=4" in (ROOT / "native-android/app/src/main/cpp/FixedStepClock.h").read_text(encoding="utf-8"),
        "match simulation must use stable 60 Hz steps with bounded catch-up")
require("fixedStepClock.reset()" in engine and "if(paused)fixedStepClock.reset()" in engine,
        "paused match must clear accumulated time and never jump forward on resume")
require((ROOT / "tools/test_fixed_step_clock.cpp").is_file(),
        "fixed-step accumulator must have a host C++ regression test")
require("void queueSphere(" in engine and "void flushSphereInstances(" in engine,
        "procedural sphere body parts must be queued for a shared GLES3 instanced draw")
require("glDrawArraysInstanced(GL_TRIANGLES,0,sphereMesh.count" in engine and "glVertexAttribDivisor(location,1)" in engine,
        "player primitives must use per-instance transforms and colors in one batched draw")
require("flushSphereInstances(vp);" in engine and "sphereInstances.clear();" in engine and "draw(sphereMesh" not in engine,
        "the player/ball sphere queue must flush once per frame without individual sphere draw calls")
require("drawLimb(vp," not in engine,
        "articulated limb segments must use the batched sphere renderer")
require("GltfAssetPipeline.h" in engine and "third_party/cgltf/cgltf_impl.cpp" in (ROOT / "native-android/app/src/main/cpp/CMakeLists.txt").read_text(encoding="utf-8"),
        "native Android renderer must compile the MIT cgltf 2.0 parser as its model import boundary")
require((ROOT / "tools/test_gltf_asset_pipeline.cpp").is_file() and "inspectGltfMemory(" in (ROOT / "native-android/app/src/main/cpp/GltfAssetPipeline.h").read_text(encoding="utf-8"),
        "GLB/glTF memory parser must have a host regression test and reject invalid data")
gltf_pipeline = (ROOT / "native-android/app/src/main/cpp/GltfAssetPipeline.h").read_text(encoding="utf-8")
gltf_tests = (ROOT / "tools/test_gltf_asset_pipeline.cpp").read_text(encoding="utf-8")
require("loadGltfCharacterMemory(" in gltf_pipeline and "GltfCharacterPrimitive" in gltf_pipeline,
        "glTF loader must extract skinned triangle geometry rather than only inspect metadata")
require("makeSkinnedProgram()" in engine and "glDrawElements(GL_TRIANGLES" in engine and "GL_UNIFORM_BUFFER" in engine,
        "imported skinned characters must be uploaded and drawn through the GLES 3.0 skinning path")
require("const char* SKIN_VS=" in engine and "const char* SKIN_FS=" in engine,
        "GLES skinned renderer must define its vertex and fragment shaders")
require("nativeLoadPlayerModel" in activity and "players/nova_humanoid.glb" in activity,
        "Android must load the optional GLB asset on the active OpenGL context")
require("drawImportedPlayer(" in engine and "if(drawImportedPlayer(" in engine,
        "match actors must prefer the imported humanoid renderer when a valid model is available")
require("fallback" in (ROOT / "native-android/app/src/main/assets/players/NOVA_HUMANOID_MODEL_GUIDE.md").read_text(encoding="utf-8"),
        "missing or invalid humanoid assets must retain the procedural fallback")

require("cgltf_attribute_type_joints" in gltf_pipeline and "cgltf_attribute_type_weights" in gltf_pipeline,
        "glTF loader must read standard joint and weight vertex attributes")
require("evaluateGltfSkinMatrices(" in gltf_pipeline and "skinGltfPosition(" in gltf_pipeline,
        "glTF animation must evaluate joint hierarchy and provide a CPU skinning fallback")
require("GltfInterpolation::CubicSpline" in gltf_pipeline and "h00* p0" not in gltf_pipeline,
        "glTF animation evaluator must support STEP, LINEAR and cubic-spline interpolation")
require("loadGltfCharacterMemory(" in gltf_tests and "skinGltfPosition(" in gltf_tests and "CubicSpline" in gltf_tests,
        "host tests must exercise skinned mesh import, CPU deformation and cubic interpolation")

require("std::array<V3,22> players" in engine, "native match must retain 22 player actors")
require("void updateKeeper" in engine and "takeShot" in engine,
        "basic goalkeeper and opponent decision logic must remain connected")
require("habilidades catalogadas (no integradas)" in activity and "técnicas catalogadas (no integradas)" in activity,
        "skill/technique catalogs must be clearly labeled inactive until wired to gameplay")
require('"REGATE BÁSICO"' in activity,
        "generic dribble touch action must not be presented as an activated catalog skill")
for control in ("joystickZone", "shootZone", "passZone", "skillZone", "pressZone"):
    require(control in engine, f"native touch mapping missing {control}")
for rule in ("crossedPositive", "crossedNegative", "matchPhase==0", "matchPhase=1", "matchPhase==2"):
    require(rule in engine, f"basic match phase/goal transition missing {rule}")
require("nativeStartSecondHalf" in activity and "showFullTimeDialog" in activity,
        "halftime and full-time UI transitions must remain connected")

print("PASS: Nova C35 vs FC Río de Argenti uses two verified 22-player rosters.")
print("PASS: Estadio del Fénix and its canonical palette are connected to the native OpenGL renderer.")
print("PASS: six goalkeeper attributes flow from canonical JSON through Java/JNI into native keeper behavior.")
print("PASS: 22-player simulation, goalkeeper/opponent AI, touch controls, goals and match phases are wired.")
print("INFO: static integration checks only; full laws of football and on-device gameplay remain pending.")
