#ifndef SCENE_SERVICE_HPP
#define SCENE_SERVICE_HPP

#include <set>

#include "dal/DeviceDal.hpp"
#include "dal/FeatDefDal.hpp"
#include "dal/InfraredDal.hpp"
#include "dal/SceneDal.hpp"
#include "dal/SceneActionDal.hpp"
#include "dal/SceneExecRecordDal.hpp"
#include "dal/SceneTriggerDal.hpp"
#include "Constants.hpp"
#include "ResponseDto.hpp"
#include "SceneDto.hpp"
#include "SmDevConfigDto.hpp"
#include "SceneExecutor.hpp"

class SceneService
{
private:
    dataAccess::SceneModel dtoToModel(const oatpp::Object<SceneDto> &dto);
    oatpp::Object<SceneDto> modelToDto(const dataAccess::SceneModel &model);
    std::unordered_map<std::string, std::string> convertToStdMap(const oatpp::UnorderedMap<oatpp::String, oatpp::String> &oatppMap);
    oatpp::UnorderedMap<oatpp::String, oatpp::String> mapToOatppMap(const std::unordered_map<std::string, std::string> &stdMap);
    oatpp::List<oatpp::UnorderedMap<oatpp::String, oatpp::String>> convertToOatppList(const std::list<std::unordered_map<std::string, std::string>> &stdList);

    std::vector<dataAccess::SceneTaskAction> processActions(const int &sceneId, int level, std::set<unsigned int> &visitedScenes);

public:
    SceneService() {};
    virtual ~SceneService() {};

    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<SceneDto>>>> getScenes();
    oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<SceneDto>>>> getScenesWithNotInclude(const int &sceneId);
    bool execute(const int &sceneId, const std::string &execType);
    oatpp::Object<ResponseDto<oatpp::Object<SmDevConfigDto>>> getSmartDevData();
    oatpp::Object<ResponseDto<oatpp::Object<SceneDto>>> getSceneById(const int &sceneId);
    oatpp::Object<ResponseDto<oatpp::Boolean>> createScene(const oatpp::Object<SceneDto> &sceneDto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> updateStatus(const int &sceneId, bool enable);
    oatpp::Object<ResponseDto<oatpp::Boolean>> updateScene(const oatpp::Object<SceneDto> &sceDto);
    oatpp::Object<ResponseDto<oatpp::Boolean>> deleteScene(const int &sceneId);

    std::vector<unsigned int> retrieveSceneForTrigger(const unsigned int &deviceId, const std::string &attrName);
};

#endif