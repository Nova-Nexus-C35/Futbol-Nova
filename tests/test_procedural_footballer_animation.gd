extends SceneTree

const FootballerVisual = preload("res://scripts/gameplay/procedural_footballer_visual.gd")

var _checks := 0

func _initialize() -> void:
	call_deferred("_run")

func _check(condition: bool, message: String) -> bool:
	_checks += 1
	if not condition:
		push_error("PROCEDURAL FOOTBALLER ANIMATION TEST: " + message)
		quit(1)
		return false
	return true

func _run() -> void:
	var idle_pose := FootballerVisual.gait_pose(PI * 0.5, 0.0)
	if not _check(is_zero_approx(float(idle_pose.left_leg)), "idle must keep the legs still"): return
	if not _check(is_zero_approx(float(idle_pose.left_arm)), "idle must keep the arms still"): return

	var running_pose := FootballerVisual.gait_pose(PI * 0.5, 1.0)
	if not _check(float(running_pose.left_leg) > 0.5, "the left leg must stride forward during the cycle"): return
	if not _check(float(running_pose.right_leg) < -0.5, "the right leg must counter-swing"): return
	if not _check(float(running_pose.left_arm) > 0.3, "the arms must counter-swing with the legs"): return
	if not _check(float(running_pose.body_bob) >= 0.0, "body bob must remain non-negative"): return

	var clamped_pose := FootballerVisual.gait_pose(PI * 0.5, 5.0)
	if not _check(is_equal_approx(float(clamped_pose.left_leg), float(running_pose.left_leg)), "blend must clamp to the supported range"): return

	var visual = FootballerVisual.new()
	root.add_child(visual)
	visual.set_motion(3.0, 6.0)
	if not _check(visual.is_inside_tree(), "the procedural visual must initialize as a scene node"): return
	visual.queue_free()

	print("PROCEDURAL FOOTBALLER ANIMATION TEST: PASS (%d checks)" % _checks)
	quit(0)
