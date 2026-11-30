#include <cmath>
#include <cstring>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include "GltfAssetPipeline.h"
static void expect(bool ok,const char*message){if(!ok){std::cerr<<"FAIL: "<<message<<"\n";std::exit(1);}}
static bool near(float a,float b){return std::abs(a-b)<0.001f;}
int main(){
 const char valid[]="{\"asset\":{\"version\":\"2.0\",\"generator\":\"Futbol Nova test\"},\"scene\":0,\"scenes\":[{\"nodes\":[0]}],\"nodes\":[{\"name\":\"Root\"}]}";
 futbolnova::GltfAssetInfo info;std::string error;
 expect(futbolnova::inspectGltfMemory(valid,sizeof(valid)-1,info,error),"valid glTF 2.0 JSON must parse and validate");

 expect(info.nodeCount==1&&info.meshCount==0,"parser must report scene node counts accurately");
 const std::string glbJson=R"GLB({"asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":[0]}],"nodes":[{"name":"GLBRoot"}]})GLB";
 std::string paddedJson=glbJson;while(paddedJson.size()%4)paddedJson.push_back(' ');
 std::vector<uint8_t> glb(20+paddedJson.size(),0);
 auto writeU32=[&](size_t offset,uint32_t value){for(int byte=0;byte<4;byte++)glb[offset+(size_t)byte]=(uint8_t)((value>>(byte*8))&0xff);};
 writeU32(0,0x46546c67u);writeU32(4,2u);writeU32(8,(uint32_t)glb.size());
 writeU32(12,(uint32_t)paddedJson.size());writeU32(16,0x4e4f534au);
 std::memcpy(glb.data()+20,paddedJson.data(),paddedJson.size());
 expect(futbolnova::inspectGltfMemory(glb.data(),glb.size(),info,error),"binary GLB container must parse and validate");
 expect(info.nodeCount==1,"GLB parser must expose scene node metadata");

 const char malformed[]="{not-json";
 expect(!futbolnova::inspectGltfMemory(malformed,sizeof(malformed)-1,info,error),"malformed glTF must fail closed");
 expect(!error.empty(),"malformed asset must return a diagnostic");
 expect(!futbolnova::inspectGltfMemory(nullptr,0,info,error),"empty asset must fail closed");
 expect(!info.hasSkinnedAnimatedMesh(),"static scene without mesh/skin/animation must not be accepted as a skinned footballer");

 const char skinned[] = R"GLTF({"asset":{"version":"2.0","generator":"Futbol Nova test fixture","copyright":"Test CC-BY attribution"},"scene":0,"scenes":[{"nodes":[0]}],"nodes":[{"name":"PlayerRoot","children":[1],"mesh":0,"skin":0},{"name":"Hips"}],"meshes":[{"name":"PlayerMesh","primitives":[{"attributes":{"POSITION":0,"JOINTS_0":1,"WEIGHTS_0":2},"indices":3}]}],"skins":[{"name":"Humanoid","joints":[1],"skeleton":1,"inverseBindMatrices":4}],"animations":[{"name":"IdleToRun","samplers":[{"input":5,"output":6,"interpolation":"LINEAR"}],"channels":[{"sampler":0,"target":{"node":1,"path":"translation"}}]}],"buffers":[{"byteLength":200,"uri":"data:application/octet-stream;base64,AAAAvwAAAAAAAAAAAAAAPwAAAAAAAAAAAAAAAAAAgD8AAAAAAAAAAAAAAAAAAAAAAACAPwAAAAAAAAAAAAAAAAAAgD8AAAAAAAAAAAAAAAAAAIA/AAAAAAAAAAAAAAAAAAABAAIAAAAAAIA/AAAAAAAAAAAAAAAAAAAAAAAAgD8AAAAAAAAAAAAAAAAAAAAAAACAPwAAAAAAAAAAAAAAAAAAAAAAAIA/AAAAAAAAgD8AAAAAAAAAAAAAAAAAAAAAAACAPwAAAAA="}],"bufferViews":[{"buffer":0,"byteOffset":0,"byteLength":36},{"buffer":0,"byteOffset":36,"byteLength":12},{"buffer":0,"byteOffset":48,"byteLength":48},{"buffer":0,"byteOffset":96,"byteLength":6},{"buffer":0,"byteOffset":104,"byteLength":64},{"buffer":0,"byteOffset":168,"byteLength":8},{"buffer":0,"byteOffset":176,"byteLength":24}],"accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3","min":[-0.5,0,0],"max":[0.5,1,0]},{"bufferView":1,"componentType":5121,"count":3,"type":"VEC4"},{"bufferView":2,"componentType":5126,"count":3,"type":"VEC4"},{"bufferView":3,"componentType":5123,"count":3,"type":"SCALAR"},{"bufferView":4,"componentType":5126,"count":1,"type":"MAT4"},{"bufferView":5,"componentType":5126,"count":2,"type":"SCALAR","min":[0],"max":[1]},{"bufferView":6,"componentType":5126,"count":2,"type":"VEC3"}]})GLTF";
 futbolnova::GltfCharacterAsset character;
 expect(futbolnova::loadGltfCharacterMemory(skinned,sizeof(skinned)-1,character,error),"embedded skinned glTF fixture must load");
 expect(character.valid&&character.joints.size()==1,"loader must extract one humanoid joint");
 expect(character.copyright=="Test CC-BY attribution","loader must preserve source attribution metadata for licensed models");
 expect(character.primitives.size()==1&&character.vertexCount()==3,"loader must extract the skinned triangle mesh");
 expect(character.primitives[0].indices.size()==3,"loader must preserve mesh indices");
 expect(character.animations.size()==1&&character.animations[0].name=="IdleToRun","loader must extract animation clips");
 expect(character.animations[0].duration==1.0f,"clip duration must come from animation keyframe times");
 const auto& vertex=character.primitives[0].vertices[0];
 expect(vertex.joints[0]==0&&near(vertex.weights[0],1.0f),"vertex joint weights must be decoded and normalized");
 float pose[4]{};
 expect(futbolnova::sampleGltfTrack(character.animations[0].tracks[0],.5f,pose,4),"animation sampler must evaluate intermediate time");
 expect(near(pose[1],.5f),"linear translation animation must interpolate between keyframes");
 std::vector<std::array<float,16>> skinMatrices;
 expect(futbolnova::evaluateGltfSkinMatrices(character,0,.5f,skinMatrices),"hierarchical skin matrices must evaluate");
 expect(skinMatrices.size()==1&&near(skinMatrices[0][13],.5f),"animated joint matrix must include sampled translation");
 const auto skinnedPosition=futbolnova::skinGltfPosition(character.primitives[0].vertices[0],skinMatrices);
 expect(near(skinnedPosition[1],.5f),"CPU skinning fallback must deform vertex positions using joint weights");
 futbolnova::GltfAnimationTrack cubic;
 cubic.joint=0;cubic.path=futbolnova::GltfTrackPath::Translation;cubic.interpolation=futbolnova::GltfInterpolation::CubicSpline;cubic.components=3;
 cubic.times={0.0f,1.0f};cubic.values={0,0,0, 0,0,0, 0,0,0, 0,0,0, 0,1,0, 0,0,0};
 float cubicPose[4]{};
 expect(futbolnova::sampleGltfTrack(cubic,.5f,cubicPose,4),"cubic spline animation must be sampled");
 expect(near(cubicPose[1],.5f),"cubic spline Hermite interpolation must produce the expected midpoint");

 std::ifstream modelFile("native-android/app/src/main/assets/players/nova_humanoid.glb",std::ios::binary);
 expect(modelFile.good(),"licensed humanoid GLB must be present in Android assets");
 std::vector<uint8_t> modelBytes((std::istreambuf_iterator<char>(modelFile)),std::istreambuf_iterator<char>());
 futbolnova::GltfCharacterAsset realPlayer;
 expect(futbolnova::loadGltfCharacterMemory(modelBytes.data(),modelBytes.size(),realPlayer,error),"bundled humanoid GLB must load through the production character parser");
 expect(realPlayer.valid&&realPlayer.joints.size()>0&&realPlayer.joints.size()<=128,"bundled humanoid GLB must have a supported skeleton");
 expect(realPlayer.vertexCount()>0&&!realPlayer.primitives.empty(),"bundled humanoid GLB must contain drawable skinned geometry");
 expect(realPlayer.materials.size()>=5,"bundled humanoid GLB must expose separate kit, skin and detail materials");
 bool hasShirtMaterial=false,hasSkinMaterial=false;
 for(const auto& material:realPlayer.materials){
  hasShirtMaterial=hasShirtMaterial||material.name.find("Shirt")!=std::string::npos;
  hasSkinMaterial=hasSkinMaterial||material.name.find("Skin")!=std::string::npos;
 }
 expect(hasShirtMaterial&&hasSkinMaterial,"bundled humanoid GLB must separate shirt and skin materials for kit recoloring");

 bool hasIdle=false,hasWalk=false,hasRun=false;
 for(const auto& clip:realPlayer.animations){
  hasIdle=hasIdle||clip.name.find("Idle")!=std::string::npos;
  hasWalk=hasWalk||clip.name.find("Walk")!=std::string::npos;
  hasRun=hasRun||clip.name.find("Run")!=std::string::npos;
 }
 expect(hasIdle&&hasWalk&&hasRun,"bundled humanoid GLB must provide idle, walk and run animation clips");
 std::cout<<"PASS: glTF parse, skinned mesh, joints, weights, animation sampling and skin matrices.\n";
}
