#pragma once

#ifndef SCENE_TRIGGER_DTO_hpp
#define SCENE_TRIGGER_DTO_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class SceneTriggerDto : public oatpp::DTO
{

public:
    DTO_INIT(SceneTriggerDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, sceneId);
    DTO_FIELD(Int32, thingId);
    DTO_FIELD(String, thingName);
    DTO_FIELD(String, type);
    DTO_FIELD(UnorderedFields<String>, params);
    DTO_FIELD(String, event);
    DTO_FIELD(String, execMode);
    DTO_FIELD(String, description);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)
#endif
