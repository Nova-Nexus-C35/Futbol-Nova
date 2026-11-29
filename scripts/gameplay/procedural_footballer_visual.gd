extends Node3D

## Lightweight procedural humanoid rig for the 21 AI footballers.
## It is a mobile-friendly visual layer; gameplay movement remains in the match controller.

var _motion_blend := 0.0
var _phase := 0.0
var _torso: Node3D
var _left_arm: Node3D
var _right_arm: Node3D
var _left_leg: Node3D
var _right_leg: Node3D

func _ready() -> void:
	_build_visual_rig()

func set_team_colors(kit_color: Color, shorts_color: Color) -> void:
	# Called before the node enters the tree; materials are built in _ready.
	set_meta("kit_color", kit_color)
	set_meta("shorts_color", shorts_color)

func set_motion(speed: float, maximum_speed: float) -> void:
	if not is_finite(speed) or not is_finite(maximum_speed) or maximum_speed <= 0.0:
		_motion_blend = 0.0
		return
	_motion_blend = clampf(speed / maximum_speed, 0.0, 1.0)

static func gait_pose(phase: float, blend: float) -> Dictionary:
	var weight := clampf(blend, 0.0, 1.0)
	var stride := sin(phase) * 0.58 * weight
	var counter_stride := -stride
	return {
		"left_leg": stride,
		"right_leg": counter_stride,
		"left_arm": counter_stride * 0.72,
		"right_arm": stride * 0.72,
		"body_bob": absf(sin(phase * 2.0)) * 0.035 * weight
	}

func _process(delta: float) -> void:
	if not is_inside_tree():
		return
	if _motion_blend > 0.01:
		_phase = fposmod(_phase + delta * lerpf(0.0, 10.0, _motion_blend), TAU)
	var pose := gait_pose(_phase, _motion_blend)
	if is_instance_valid(_left_leg):
		_left_leg.rotation.x = lerpf(_left_leg.rotation.x, float(pose.left_leg), 14.0 * delta)
		_right_leg.rotation.x = lerpf(_right_leg.rotation.x, float(pose.right_leg), 14.0 * delta)
		_left_arm.rotation.x = lerpf(_left_arm.rotation.x, float(pose.left_arm), 12.0 * delta)
		_right_arm.rotation.x = lerpf(_right_arm.rotation.x, float(pose.right_arm), 12.0 * delta)
		_torso.position.y = 1.08 + float(pose.body_bob)

func _build_visual_rig() -> void:
	var kit_color: Color = get_meta("kit_color", Color("#D92E3A"))
	var shorts_color: Color = get_meta("shorts_color", Color("#18202B"))
	var skin := _make_material(Color("#805039"))
	var kit := _make_material(kit_color)
	var shorts := _make_material(shorts_color)
	var boots := _make_material(Color("#17191D"))

	_torso = Node3D.new()
	_torso.position.y = 1.08
	add_child(_torso)
	_add_capsule(_torso, 0.235, 0.78, kit, Vector3.ZERO)
	_add_sphere(_torso, 0.145, skin, Vector3(0.0, 0.53, 0.0))
	var shorts_mesh := BoxMesh.new()
	shorts_mesh.size = Vector3(0.43, 0.22, 0.29)
	var shorts_node := MeshInstance3D.new()
	shorts_node.mesh = shorts_mesh
	shorts_node.position.y = -0.37
	shorts_node.material_override = shorts
	_torso.add_child(shorts_node)

	_left_arm = _make_limb(Vector3(-0.275, 1.30, 0.0), 0.072, 0.54, kit, Vector3(-0.025, -0.25, 0.0))
	_right_arm = _make_limb(Vector3(0.275, 1.30, 0.0), 0.072, 0.54, kit, Vector3(0.025, -0.25, 0.0))
	_left_leg = _make_limb(Vector3(-0.13, 0.70, 0.0), 0.105, 0.66, shorts, Vector3(0.0, -0.30, 0.0))
	_right_leg = _make_limb(Vector3(0.13, 0.70, 0.0), 0.105, 0.66, shorts, Vector3(0.0, -0.30, 0.0))
	_add_boot(_left_leg, boots)
	_add_boot(_right_leg, boots)

func _make_limb(origin: Vector3, radius: float, height: float, material: Material, mesh_offset: Vector3) -> Node3D:
	var pivot := Node3D.new()
	pivot.position = origin
	add_child(pivot)
	_add_capsule(pivot, radius, height, material, mesh_offset)
	return pivot

func _add_capsule(parent: Node3D, radius: float, height: float, material: Material, offset: Vector3) -> void:
	var mesh := CapsuleMesh.new()
	mesh.radius = radius
	mesh.height = height
	var node := MeshInstance3D.new()
	node.mesh = mesh
	node.position = offset
	node.material_override = material
	parent.add_child(node)

func _add_sphere(parent: Node3D, radius: float, material: Material, offset: Vector3) -> void:
	var mesh := SphereMesh.new()
	mesh.radius = radius
	mesh.height = radius * 2.0
	var node := MeshInstance3D.new()
	node.mesh = mesh
	node.position = offset
	node.material_override = material
	parent.add_child(node)

func _add_boot(parent: Node3D, material: Material) -> void:
	var mesh := BoxMesh.new()
	mesh.size = Vector3(0.20, 0.12, 0.32)
	var node := MeshInstance3D.new()
	node.mesh = mesh
	node.position = Vector3(0.0, -0.62, -0.055)
	node.material_override = material
	parent.add_child(node)

func _make_material(color: Color) -> StandardMaterial3D:
	var material := StandardMaterial3D.new()
	material.albedo_color = color
	material.roughness = 0.88
	return material
