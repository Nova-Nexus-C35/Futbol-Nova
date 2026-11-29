extends SceneTree

const AnimationModule = preload("res://modules/nova_3d_animation/nova_3d_animation.gd")

var _checks := 0

func _initialize() -> void:
	call_deferred("_run")

func _check(condition: bool, message: String) -> bool:
	_checks += 1
	if not condition:
		push_error("NOVA 3D ANIMATION TEST: " + message)
		quit(1)
		return false
	return true

func _run() -> void:
	var driver := AnimationModule.new()
	root.add_child(driver)
	if not _check(driver.active_state == "idle", "the initial state must be idle"): return
	if not _check(driver.supported_states().has("dribble"), "dribble must be supported"): return
	if not _check(driver.supported_states().has("celebration"), "celebration must be supported"): return

	var emitted: Array[String] = []
	driver.state_changed.connect(func(state_name: String) -> void:
		emitted.append(state_name)
	)

	driver.play_state("run")
	if not _check(driver.active_state == "run", "run must become active"): return
	if not _check(emitted == ["run"], "one state change must emit exactly once"): return

	driver.play_state("run")
	if not _check(emitted.size() == 1, "repeating the current state must not emit again"): return

	driver.play_state("sprint")
	if not _check(driver.active_state == "sprint", "sprint must replace run"): return
	if not _check(emitted == ["run", "sprint"], "transitions must emit in order"): return

	driver.play_state("not_a_real_animation")
	if not _check(driver.active_state == "sprint", "an unknown state must not replace the active state"): return
	if not _check(emitted.size() == 2, "an unknown state must not emit a transition"): return

	driver.play_state("idle")
	if not _check(driver.active_state == "idle", "the driver must return to idle"): return
	if not _check(emitted.size() == 3, "returning to idle must emit once"): return

	driver.free()
	print("NOVA 3D ANIMATION TEST: PASS (%d checks)" % _checks)
	quit(0)
