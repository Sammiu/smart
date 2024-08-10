#pragma once

#ifndef SCENE_ACTION_DTO_hpp
#define SCENE_ACTION_DTO_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class SceneActionDto : public oatpp::DTO
{

public:
    DTO_INIT(SceneActionDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, sceneId);
    DTO_FIELD(Int32, thingId);
    DTO_FIELD(String, thingName);
    DTO_FIELD(String, type);
    DTO_FIELD(UnorderedFields<String>, params);
    DTO_FIELD(Boolean, enable);
    DTO_FIELD(String, execMode);
    DTO_FIELD(Int32, delay);
    DTO_FIELD(String, description);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)
#endif
