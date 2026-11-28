#include <cstdlib>
#include <iostream>
#include <string>
#include "GltfAssetPipeline.h"
static void expect(bool ok,const char*message){if(!ok){std::cerr<<"FAIL: "<<message<<"\n";std::exit(1);}}
int main(){
 const char valid[]="{\"asset\":{\"version\":\"2.0\",\"generator\":\"Futbol Nova test\"},\"scene\":0,\"scenes\":[{\"nodes\":[0]}],\"nodes\":[{\"name\":\"Root\"}]}";
 futbolnova::GltfAssetInfo info;std::string error;
 expect(futbolnova::inspectGltfMemory(valid,sizeof(valid)-1,info,error),"valid glTF 2.0 JSON must parse and validate");
 expect(info.nodeCount==1&&info.meshCount==0,"parser must report scene node counts accurately");
 const char malformed[]="{not-json";
 expect(!futbolnova::inspectGltfMemory(malformed,sizeof(malformed)-1,info,error),"malformed glTF must fail closed");
 expect(!error.empty(),"malformed asset must return a diagnostic");
 expect(!futbolnova::inspectGltfMemory(nullptr,0,info,error),"empty asset must fail closed");
 expect(!info.hasSkinnedAnimatedMesh(),"static scene without a mesh/skin/animation must not be accepted as a skinned footballer");
 std::cout<<"PASS: cgltf parses valid glTF 2.0 data and rejects malformed/empty assets.\n";
}
