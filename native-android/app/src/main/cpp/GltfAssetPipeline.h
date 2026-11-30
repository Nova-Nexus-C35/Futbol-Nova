#pragma once
#include <cstddef>
#include <algorithm>
#include <string>
#include <vector>
#include <utility>
#include <array>
#include <cstdint>
#include <cmath>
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

inline bool inspectGltfMemory(const void* bytes,size_t byteCount,GltfAssetInfo& info,std::string& error){
    info=GltfAssetInfo{};error.clear();
    if(!bytes||!byteCount){error="empty_asset";return false;}
    cgltf_options options{};cgltf_data* data=nullptr;
    cgltf_result result=cgltf_parse(&options,bytes,byteCount,&data);
    if(result!=cgltf_result_success){error=std::string("parse:")+gltfResultName(result);if(data)cgltf_free(data);return false;}
    result=cgltf_validate(data);
    if(result!=cgltf_result_success){error=std::string("validate:")+gltfResultName(result);cgltf_free(data);return false;}
    info.nodeCount=data->nodes_count;info.meshCount=data->meshes_count;info.skinCount=data->skins_count;
    info.animationCount=data->animations_count;info.materialCount=data->materials_count;
    cgltf_free(data);return true;
}

// Parse and validate a glTF 2.0 JSON or GLB memory block without taking ownership
// of the caller's bytes. This is the lightweight import boundary for future player assets.

struct GltfCharacterVertex {
    std::array<float,3> position{{0,0,0}},normal{{0,1,0}};
    std::array<float,2> uv{{0,0}};
    std::array<uint16_t,4> joints{{0,0,0,0}};
    std::array<float,4> weights{{1,0,0,0}};
};
struct GltfCharacterPrimitive { std::vector<GltfCharacterVertex> vertices; std::vector<uint32_t> indices; int materialIndex=-1; };
struct GltfCharacterMaterial { std::string name; std::array<float,4> baseColorFactor{{1,1,1,1}}; };
struct GltfCharacterJoint {
    std::string name; int parent=-1;
    std::array<float,3> translation{{0,0,0}},scale{{1,1,1}};
    std::array<float,4> rotation{{0,0,0,1}};
    std::array<float,16> inverseBind{{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}};
    std::array<float,16> parentWorld{{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}};
    std::array<float,16> localMatrix{{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}};
    bool hasMatrix=false;
};
enum class GltfTrackPath { Translation,Rotation,Scale };
enum class GltfInterpolation { Step,Linear,CubicSpline };
struct GltfAnimationTrack { int joint=-1; GltfTrackPath path=GltfTrackPath::Translation; GltfInterpolation interpolation=GltfInterpolation::Linear; size_t components=3; std::vector<float> times,values; };
struct GltfAnimationClip { std::string name; float duration=0; std::vector<GltfAnimationTrack> tracks; };
struct GltfSkinPoseScratch {
    std::vector<std::array<float,3>> translations,scales;
    std::vector<std::array<float,4>> rotations;
    std::vector<std::array<float,16>> world,matrices;
    std::vector<uint8_t> state,animated;
};
struct GltfCharacterAsset {
    std::vector<GltfCharacterPrimitive> primitives;
    std::vector<GltfCharacterMaterial> materials;
    std::vector<GltfCharacterJoint> joints;
    std::vector<GltfAnimationClip> animations;
    std::string copyright,generator;
    bool valid=false;
    std::array<float,16> meshNodeWorld{{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}};
    size_t vertexCount()const{size_t n=0;for(const auto&p:primitives)n+=p.vertices.size();return n;}
};
inline int gltfJointIndex(const cgltf_data* data,const cgltf_node* node){
    if(!node)return -1;
    for(cgltf_size i=0;i<data->skins_count;i++)for(cgltf_size j=0;j<data->skins[i].joints_count;j++)if(data->skins[i].joints[j]==node)return (int)j;
    return -1;
}
inline bool unpackFloats(const cgltf_accessor* a,std::vector<float>& out){
    if(!a)return false;
    const cgltf_size count=cgltf_accessor_unpack_floats(a,nullptr,0);
    if(count==0||count>16000000)return false;
    out.resize(count);
    return cgltf_accessor_unpack_floats(a,out.data(),count)==count;
}
// Supports embedded GLB buffers and glTF data URIs. External URI files are
// intentionally rejected here; Android's asset resolver supplies those later.
inline bool loadGltfCharacterMemory(const void* bytes,size_t byteCount,GltfCharacterAsset& out,std::string& error){
    out=GltfCharacterAsset{};error.clear();
    if(!bytes||byteCount==0){error="empty_asset";return false;}
    cgltf_options options{};cgltf_data* data=nullptr;
    cgltf_result result=cgltf_parse(&options,bytes,byteCount,&data);
    if(result!=cgltf_result_success){error=std::string("parse:")+gltfResultName(result);if(data)cgltf_free(data);return false;}
    auto fail=[&](const std::string& message){error=message;cgltf_free(data);out=GltfCharacterAsset{};return false;};
    result=cgltf_validate(data);
    if(result!=cgltf_result_success)return fail(std::string("validate:")+gltfResultName(result));
    result=cgltf_load_buffers(&options,data,nullptr);
    if(result!=cgltf_result_success)return fail(std::string("buffers:")+gltfResultName(result));
    if(data->asset.copyright)out.copyright=data->asset.copyright;
    if(data->asset.generator)out.generator=data->asset.generator;
    out.materials.resize(data->materials_count);
    for(cgltf_size mi=0;mi<data->materials_count;mi++){
        const cgltf_material& source=data->materials[mi];
        auto& material=out.materials[mi];
        material.name=source.name?source.name:("material_"+std::to_string(mi));
        if(source.has_pbr_metallic_roughness)
            std::copy(source.pbr_metallic_roughness.base_color_factor,
                      source.pbr_metallic_roughness.base_color_factor+4,
                      material.baseColorFactor.begin());
    }
    if(data->skins_count==0||data->animations_count==0)return fail("character_requires_skin_and_animation");
    if(data->skins_count>1)return fail("multiple_skins_not_supported_yet");
    const cgltf_skin& skin=data->skins[0];
    if(skin.joints_count==0||skin.joints_count>128)return fail("joint_count_out_of_supported_range");
    cgltf_node* meshNode=nullptr;
    for(cgltf_size i=0;i<data->nodes_count;i++)if(data->nodes[i].mesh&&data->nodes[i].skin==&data->skins[0]){meshNode=&data->nodes[i];break;}
    if(!meshNode||!meshNode->mesh)return fail("skinned_mesh_node_missing");
    cgltf_node_transform_world(meshNode,out.meshNodeWorld.data());
    if(meshNode->mesh->primitives_count==0||meshNode->mesh->primitives_count>32)return fail("primitive_count_out_of_range");
    out.joints.resize(skin.joints_count);
    for(cgltf_size i=0;i<skin.joints_count;i++){
        const cgltf_node* node=skin.joints[i];auto& joint=out.joints[i];
        joint.name=node->name?node->name:("joint_"+std::to_string(i));
        joint.parent=gltfJointIndex(data,node->parent);
        if(node->parent&&joint.parent<0)cgltf_node_transform_world(node->parent,joint.parentWorld.data());
        if(node->has_matrix){joint.hasMatrix=true;cgltf_node_transform_local(node,joint.localMatrix.data());}
        if(node->has_translation)std::copy(node->translation,node->translation+3,joint.translation.begin());
        if(node->has_rotation)std::copy(node->rotation,node->rotation+4,joint.rotation.begin());
        if(node->has_scale)std::copy(node->scale,node->scale+3,joint.scale.begin());
    }
    if(skin.inverse_bind_matrices){
        std::vector<float> matrices;
        if(!unpackFloats(skin.inverse_bind_matrices,matrices)||matrices.size()!=skin.joints_count*16)return fail("invalid_inverse_bind_matrices");
        for(cgltf_size i=0;i<skin.joints_count;i++)std::copy(matrices.begin()+i*16,matrices.begin()+(i+1)*16,out.joints[i].inverseBind.begin());
    }
    for(cgltf_size pi=0;pi<meshNode->mesh->primitives_count;pi++){
        const cgltf_primitive& source=meshNode->mesh->primitives[pi];
        if(source.type!=cgltf_primitive_type_triangles)return fail("only_triangle_primitives_supported");
        const cgltf_accessor* position=cgltf_find_accessor(&source,cgltf_attribute_type_position,0);
        const cgltf_accessor* normal=cgltf_find_accessor(&source,cgltf_attribute_type_normal,0);
        const cgltf_accessor* uv=cgltf_find_accessor(&source,cgltf_attribute_type_texcoord,0);
        const cgltf_accessor* joints=cgltf_find_accessor(&source,cgltf_attribute_type_joints,0);
        const cgltf_accessor* weights=cgltf_find_accessor(&source,cgltf_attribute_type_weights,0);
        if(!position||!joints||!weights||position->type!=cgltf_type_vec3||joints->type!=cgltf_type_vec4||weights->type!=cgltf_type_vec4)return fail("primitive_missing_position_or_skin_attributes");
        if(position->count==0||position->count>250000)return fail("vertex_count_out_of_range");
        std::vector<float> positions,normals,uvs,jointValues,weightValues;
        if(!unpackFloats(position,positions)||!unpackFloats(joints,jointValues)||!unpackFloats(weights,weightValues))return fail("primitive_attribute_unpack_failed");
        if(positions.size()!=position->count*3||jointValues.size()!=position->count*4||weightValues.size()!=position->count*4)return fail("primitive_attribute_size_mismatch");
        if(normal&&(!unpackFloats(normal,normals)||normals.size()!=position->count*3))return fail("normal_attribute_invalid");
        if(uv&&(!unpackFloats(uv,uvs)||uvs.size()!=position->count*2))return fail("uv_attribute_invalid");
        GltfCharacterPrimitive primitive;primitive.vertices.resize(position->count);
        primitive.materialIndex=source.material?(int)cgltf_material_index(data,source.material):-1;
        for(cgltf_size vi=0;vi<position->count;vi++){
            auto& v=primitive.vertices[vi];
            for(int k=0;k<3;k++){v.position[k]=positions[vi*3+k];if(normal)v.normal[k]=normals[vi*3+k];}
            if(uv)for(int k=0;k<2;k++)v.uv[k]=uvs[vi*2+k];
            float sum=0;
            for(int k=0;k<4;k++){
                float j=jointValues[vi*4+k],w=weightValues[vi*4+k];
                if(!std::isfinite(j)||j<0||j>=skin.joints_count||std::floor(j)!=j)return fail("vertex_joint_index_out_of_range");
                if(!std::isfinite(w)||w<0)return fail("vertex_skin_weight_invalid");
                v.joints[k]=(uint16_t)j;v.weights[k]=w;sum+=w;
            }
            if(sum<=0.00001f){v.weights={{1,0,0,0}};v.joints={{0,0,0,0}};}else for(float& w:v.weights)w/=sum;
        }
        if(source.indices){
            if(source.indices->count==0||source.indices->count>750000)return fail("index_count_out_of_range");
            primitive.indices.resize(source.indices->count);
            for(cgltf_size ii=0;ii<source.indices->count;ii++){size_t index=cgltf_accessor_read_index(source.indices,ii);if(index>=position->count)return fail("mesh_index_out_of_range");primitive.indices[ii]=(uint32_t)index;}
        }else{primitive.indices.resize(position->count);for(size_t i=0;i<primitive.indices.size();i++)primitive.indices[i]=(uint32_t)i;}
        out.primitives.push_back(std::move(primitive));
    }
    for(cgltf_size ai=0;ai<data->animations_count;ai++){
        const cgltf_animation& source=data->animations[ai];
        GltfAnimationClip clip;clip.name=source.name?source.name:("animation_"+std::to_string(ai));
        for(cgltf_size ci=0;ci<source.channels_count;ci++){
            const cgltf_animation_channel& channel=source.channels[ci];
            const int joint=gltfJointIndex(data,channel.target_node);
            if(joint<0||!channel.sampler||!channel.sampler->input||!channel.sampler->output)continue;
            GltfTrackPath path;size_t components=0;
            if(channel.target_path==cgltf_animation_path_type_translation){path=GltfTrackPath::Translation;components=3;}
            else if(channel.target_path==cgltf_animation_path_type_rotation){path=GltfTrackPath::Rotation;components=4;}
            else if(channel.target_path==cgltf_animation_path_type_scale){path=GltfTrackPath::Scale;components=3;}
            else continue;
            
            GltfAnimationTrack track;track.joint=joint;track.path=path;track.components=components;
            track.interpolation=channel.sampler->interpolation==cgltf_interpolation_type_step?GltfInterpolation::Step:(channel.sampler->interpolation==cgltf_interpolation_type_cubic_spline?GltfInterpolation::CubicSpline:GltfInterpolation::Linear);
            if(!unpackFloats(channel.sampler->input,track.times)||!unpackFloats(channel.sampler->output,track.values))return fail("animation_accessor_unpack_failed");
            if(track.times.empty()||track.values.size()!=track.times.size()*components*(track.interpolation==GltfInterpolation::CubicSpline?3:1))return fail("animation_keyframe_size_mismatch");
            for(float t:track.times){if(!std::isfinite(t)||t<0)return fail("animation_time_invalid");clip.duration=std::max(clip.duration,t);}
            clip.tracks.push_back(std::move(track));
        }
        if(!clip.tracks.empty())out.animations.push_back(std::move(clip));
    }
    if(out.animations.empty())return fail("no_joint_animation_channels");
    out.valid=true;cgltf_free(data);return true;
}

inline std::array<float,16> gltfMultiply4x4(const std::array<float,16>& a,const std::array<float,16>& b){
    std::array<float,16> r{};
    for(int c=0;c<4;c++)for(int row=0;row<4;row++)for(int k=0;k<4;k++)r[c*4+row]+=a[k*4+row]*b[c*4+k];
    return r;
}
inline std::array<float,16> gltfComposeTRS(const std::array<float,3>& t,const std::array<float,4>& q,const std::array<float,3>& s){
    const float x=q[0],y=q[1],z=q[2],w=q[3];
    std::array<float,16> m{};
    m[0]=(1-2*y*y-2*z*z)*s[0];m[1]=(2*x*y+2*w*z)*s[0];m[2]=(2*x*z-2*w*y)*s[0];
    m[4]=(2*x*y-2*w*z)*s[1];m[5]=(1-2*x*x-2*z*z)*s[1];m[6]=(2*y*z+2*w*x)*s[1];
    m[8]=(2*x*z+2*w*y)*s[2];m[9]=(2*y*z-2*w*x)*s[2];m[10]=(1-2*x*x-2*y*y)*s[2];
    m[12]=t[0];m[13]=t[1];m[14]=t[2];m[15]=1;
    return m;
}
inline bool gltfInvert4x4(const std::array<float,16>& input,std::array<float,16>& output){
    float a[4][8]{};
    for(int r=0;r<4;r++){for(int c=0;c<4;c++)a[r][c]=input[c*4+r];a[r][r+4]=1.0f;}
    for(int c=0;c<4;c++){
        int pivot=c;for(int r=c+1;r<4;r++)if(std::abs(a[r][c])>std::abs(a[pivot][c]))pivot=r;
        if(std::abs(a[pivot][c])<1e-8f)return false;
        if(pivot!=c)for(int k=0;k<8;k++)std::swap(a[pivot][k],a[c][k]);
        float divisor=a[c][c];for(int k=0;k<8;k++)a[c][k]/=divisor;
        for(int r=0;r<4;r++)if(r!=c){float factor=a[r][c];for(int k=0;k<8;k++)a[r][k]-=factor*a[c][k];}
    }
    for(int r=0;r<4;r++)for(int c=0;c<4;c++)output[c*4+r]=a[r][c+4];
    return true;
}
inline bool sampleGltfTrack(const GltfAnimationTrack& track,float time,float* output,size_t outputCount);
inline bool evaluateGltfSkinMatrices(const GltfCharacterAsset& asset,size_t clipIndex,float time,GltfSkinPoseScratch& scratch){
    if(!asset.valid||clipIndex>=asset.animations.size()||asset.joints.empty())return false;
    const auto& clip=asset.animations[clipIndex];const size_t jointCount=asset.joints.size();
    scratch.translations.resize(jointCount);scratch.scales.resize(jointCount);scratch.rotations.resize(jointCount);
    scratch.animated.assign(jointCount,0);
    for(size_t i=0;i<jointCount;i++){scratch.translations[i]=asset.joints[i].translation;scratch.scales[i]=asset.joints[i].scale;scratch.rotations[i]=asset.joints[i].rotation;}
    for(const auto& track:clip.tracks){
        if(track.joint<0||(size_t)track.joint>=jointCount)return false;
        float value[4]{};if(!sampleGltfTrack(track,time,value,4))return false;
        size_t j=(size_t)track.joint;scratch.animated[j]=1;
        if(track.path==GltfTrackPath::Translation)for(int k=0;k<3;k++)scratch.translations[j][k]=value[k];
        else if(track.path==GltfTrackPath::Scale)for(int k=0;k<3;k++)scratch.scales[j][k]=value[k];
        else for(int k=0;k<4;k++)scratch.rotations[j][k]=value[k];
    }
    scratch.world.resize(jointCount);scratch.state.assign(jointCount,0);
    auto visit=[&](auto&& self,size_t index)->bool{
        if(scratch.state[index]==2)return true;
        if(scratch.state[index]==1)return false;
        scratch.state[index]=1;
        const auto& joint=asset.joints[index];
        auto local=(joint.hasMatrix&&!scratch.animated[index])?joint.localMatrix:gltfComposeTRS(scratch.translations[index],scratch.rotations[index],scratch.scales[index]);
        int parent=joint.parent;
        if(parent>=0){
            if((size_t)parent>=jointCount||!self(self,(size_t)parent))return false;
            scratch.world[index]=gltfMultiply4x4(scratch.world[(size_t)parent],local);
        }else scratch.world[index]=gltfMultiply4x4(joint.parentWorld,local);
        scratch.state[index]=2;return true;
    };
    for(size_t i=0;i<jointCount;i++)if(!visit(visit,i))return false;
    std::array<float,16> inverseMesh{};if(!gltfInvert4x4(asset.meshNodeWorld,inverseMesh))return false;
    scratch.matrices.resize(jointCount);
    for(size_t i=0;i<jointCount;i++)scratch.matrices[i]=gltfMultiply4x4(gltfMultiply4x4(inverseMesh,scratch.world[i]),asset.joints[i].inverseBind);
    return true;
}
inline bool evaluateGltfSkinMatrices(const GltfCharacterAsset& asset,size_t clipIndex,float time,std::vector<std::array<float,16>>& output){
    GltfSkinPoseScratch scratch;
    if(!evaluateGltfSkinMatrices(asset,clipIndex,time,scratch))return false;
    output=std::move(scratch.matrices);return true;
}

inline bool sampleGltfTrack(const GltfAnimationTrack& track,float time,float* output,size_t outputCount){
    if(!output||outputCount<track.components||track.times.empty())return false;
    const size_t n=track.times.size(),c=track.components;
    const size_t stride=c*(track.interpolation==GltfInterpolation::CubicSpline?3:1);
    if(track.values.size()!=n*stride)return false;
    auto keyValue=[&](size_t key)->const float*{return track.values.data()+key*stride+(track.interpolation==GltfInterpolation::CubicSpline?c:0);};
    if(n==1||time<=track.times.front()){std::copy(keyValue(0),keyValue(0)+c,output);return true;}
    if(time>=track.times.back()){std::copy(keyValue(n-1),keyValue(n-1)+c,output);return true;}
    size_t hi=1;while(hi<n&&track.times[hi]<time)hi++;
    const size_t lo=hi-1;const float span=track.times[hi]-track.times[lo],t=span>0?(time-track.times[lo])/span:0;
    if(track.interpolation==GltfInterpolation::Step)std::copy(keyValue(lo),keyValue(lo)+c,output);
    else if(track.interpolation==GltfInterpolation::CubicSpline){
        const float t2=t*t,t3=t2*t;
        const float h00=2*t3-3*t2+1,h10=t3-2*t2+t,h01=-2*t3+3*t2,h11=t3-t2;
        const float* p0=keyValue(lo);const float* m0=track.values.data()+lo*stride+2*c;
        const float* m1=track.values.data()+hi*stride;const float* p1=keyValue(hi);
        for(size_t k=0;k<c;k++)output[k]=h00*p0[k]+h10*span*m0[k]+h01*p1[k]+h11*span*m1[k];
    }else{
        const float* left=keyValue(lo);const float* right=keyValue(hi);
        if(track.path==GltfTrackPath::Rotation){
            float dot=0;for(size_t k=0;k<4;k++)dot+=left[k]*right[k];
            const float sign=dot<0?-1.0f:1.0f;
            for(size_t k=0;k<c;k++)output[k]=left[k]+(right[k]*sign-left[k])*t;
        }else for(size_t k=0;k<c;k++)output[k]=left[k]+(right[k]-left[k])*t;
    }
    if(track.path==GltfTrackPath::Rotation){
        float length=std::sqrt(output[0]*output[0]+output[1]*output[1]+output[2]*output[2]+output[3]*output[3]);
        if(length>0.00001f)for(size_t k=0;k<4;k++)output[k]/=length;
        else{output[0]=output[1]=output[2]=0;output[3]=1;}
    }
    return true;
}
inline std::array<float,3> skinGltfPosition(const GltfCharacterVertex& vertex,const std::vector<std::array<float,16>>& matrices){
    std::array<float,3> result{{0,0,0}};
    for(size_t influence=0;influence<4;influence++){
        const float weight=vertex.weights[influence];const size_t joint=vertex.joints[influence];
        if(weight<=0||joint>=matrices.size())continue;
        const auto& m=matrices[joint];const auto& p=vertex.position;
        result[0]+=weight*(m[0]*p[0]+m[4]*p[1]+m[8]*p[2]+m[12]);
        result[1]+=weight*(m[1]*p[0]+m[5]*p[1]+m[9]*p[2]+m[13]);
        result[2]+=weight*(m[2]*p[0]+m[6]*p[1]+m[10]*p[2]+m[14]);
    }
    return result;
}
}
