#ifndef SCENE_DTO_hpp
#define SCENE_DTO_hpp

#include "oatpp/core/macro/codegen.hpp"
#include "oatpp/core/Types.hpp"
#include "SceneActionDto.hpp"
#include "SceneTriggerDto.hpp"

#include OATPP_CODEGEN_BEGIN(DTO)

class SceneDto : public oatpp::DTO
{

public:
    DTO_INIT(SceneDto, DTO);

    DTO_FIELD(Int32, id);
    DTO_FIELD(Int32, spaceId);
    DTO_FIELD(String, spaceName);
    DTO_FIELD(String, name);
    DTO_FIELD(Boolean, enable);
    DTO_FIELD(String, icon);
    DTO_FIELD(Vector<oatpp::Object<SceneActionDto>>, actions);
    DTO_FIELD(Vector<oatpp::Object<SceneTriggerDto>>, triggers);
    DTO_FIELD(String, description);
    DTO_FIELD(String, createDateTime);
};

#include OATPP_CODEGEN_END(DTO)
#endif
