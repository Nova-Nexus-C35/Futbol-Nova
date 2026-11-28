#pragma once
#include <cstddef>
#include <string>
#include "cgltf.h"

namespace futbolnova {
struct GltfAssetInfo {
    size_t nodeCount=0;
    size_t meshCount=0;
    size_t skinCount=0;
    size_t animationCount=0;
    size_t materialCount=0;
    bool hasSkinnedAnimatedMesh()const{return meshCount>0&&skinCount>0&&animationCount>0;}
};

inline const char* gltfResultName(cgltf_result result){
    switch(result){
        case cgltf_result_success:return "success";
        case cgltf_result_data_too_short:return "data_too_short";
        case cgltf_result_unknown_format:return "unknown_format";
        case cgltf_result_invalid_json:return "invalid_json";
        case cgltf_result_invalid_gltf:return "invalid_gltf";
        case cgltf_result_invalid_options:return "invalid_options";
        case cgltf_result_file_not_found:return "file_not_found";
        case cgltf_result_io_error:return "io_error";
        case cgltf_result_out_of_memory:return "out_of_memory";
        case cgltf_result_legacy_gltf:return "legacy_gltf";
        default:return "unknown_result";
    }
}

// Parse and validate a glTF 2.0 JSON or GLB memory block without taking ownership
// of the caller's bytes. This is the lightweight import boundary for future player assets.
inline bool inspectGltfMemory(const void* bytes,size_t byteCount,GltfAssetInfo& info,std::string& error){
    info=GltfAssetInfo{};
    error.clear();
    if(bytes==nullptr||byteCount==0){error="empty_asset";return false;}
    cgltf_options options{};
    cgltf_data* data=nullptr;
    cgltf_result result=cgltf_parse(&options,bytes,byteCount,&data);
    if(result!=cgltf_result_success){
        error=std::string("parse:")+gltfResultName(result);
        if(data)cgltf_free(data);
        return false;
    }
    result=cgltf_validate(data);
    if(result!=cgltf_result_success){
        error=std::string("validate:")+gltfResultName(result);
        cgltf_free(data);
        return false;
    }
    info.nodeCount=data->nodes_count;
    info.meshCount=data->meshes_count;
    info.skinCount=data->skins_count;
    info.animationCount=data->animations_count;
    info.materialCount=data->materials_count;
    cgltf_free(data);
    return true;
}
}
