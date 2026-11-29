extends Node
class_name Nova3DAnimation

## Shared animation-state contract for every 3D footballer.
## The rig's AnimationTree may use one boolean condition per supported state.
signal state_changed(state_name: String)

const STATES := ["idle", "walk", "run", "sprint", "turn_left", "turn_right", "dribble", "pass_short", "pass_long", "shot", "tackle", "intercept", "jump", "header", "fall", "get_up", "celebration"]

var active_state := "idle"
var animation_tree: AnimationTree
var _tree_condition_state := ""

func bind_tree(tree: AnimationTree) -> void:
	animation_tree = tree
	_tree_condition_state = ""
	if is_instance_valid(animation_tree) and animation_tree.active:
		_apply_tree_state(active_state)

func play_state(state_name: String) -> void:
	if not STATES.has(state_name):
		push_warning("Unknown NOVA animation state: " + state_name)
		return
	if active_state == state_name:
		return

	active_state = state_name
	if is_instance_valid(animation_tree) and animation_tree.active:
		_apply_tree_state(state_name)
	state_changed.emit(state_name)

func _apply_tree_state(state_name: String) -> void:
	if not is_instance_valid(animation_tree) or not animation_tree.active:
		return
	var next_path := "parameters/conditions/" + state_name
	# Models may not implement every optional state. Check the actual tree
	# before writing so a partial rig never produces invalid-property errors.
	if not _tree_has_condition(state_name):
		_tree_condition_state = ""
		return
	# Clear the previous condition before enabling the new one. Without this,
	# locomotion/action conditions accumulate and can trigger stale transitions.
	if not _tree_condition_state.is_empty() and _tree_condition_state != state_name and _tree_has_condition(_tree_condition_state):
		animation_tree.set("parameters/conditions/" + _tree_condition_state, false)
	animation_tree.set(next_path, true)
	_tree_condition_state = state_name

func _tree_has_condition(state_name: String) -> bool:
	if not is_instance_valid(animation_tree):
		return false
	var expected_path := "parameters/conditions/" + state_name
	for property_info in animation_tree.get_property_list():
		if str(property_info.get("name", "")) == expected_path:
			return true
	return false

func supported_states() -> PackedStringArray:
	return PackedStringArray(STATES)
