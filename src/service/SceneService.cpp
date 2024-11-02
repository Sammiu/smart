#include "SceneService.hpp"

std::unordered_map<std::string, std::string> SceneService::convertToStdMap(const oatpp::UnorderedMap<oatpp::String, oatpp::String> &oatppMap)
{
    std::unordered_map<std::string, std::string> stdMap;
    for (auto &pair : *oatppMap.get())
    {
        stdMap[pair.first->c_str()] = pair.second->c_str();
    }
    return stdMap;
}

dataAccess::SceneModel SceneService::dtoToModel(const oatpp::Object<SceneDto> &dto)
{
    dataAccess::SceneModel scene;
    scene.name = dto->name;
    if (dto->id)
        scene.id = dto->id;
    if (dto->spaceId)
        scene.spaceId = dto->spaceId;
    else
        scene.spaceId = 0;
    if (dto->description)
        scene.description = dto->description;
    if (dto->enable)
        scene.enable = dto->enable;
    else
        scene.enable = true;

    if (dto->icon)
        scene.icon = dto->icon;

    if (dto->actions)
    {
        scene.actions = std::vector<dataAccess::SceneActionModel>();
        for (auto it = dto->actions->begin(); it != dto->actions->end(); ++it)
        {
            dataAccess::SceneActionModel act;
            oatpp::Object<SceneActionDto> actDto = *it;
            if (actDto->id)
                act.id = actDto->id;
            if (actDto->sceneId)
                act.sceneId = actDto->sceneId;
            if (actDto->thingId)
                act.thingId = actDto->thingId;
            else
                act.thingId = 0;
            if (actDto->type)
                act.type = actDto->type;
            if (actDto->params)
                act.params = convertToStdMap(actDto->params);
            if (actDto->enable)
                act.enable = actDto->enable;
            if (actDto->execMode)
                act.execMode = actDto->execMode;
            if (actDto->delay)
                act.delay = actDto->delay;
            if (actDto->description)
                act.description = actDto->description;
            scene.actions.push_back(act);
        }
    }

    if (dto->triggers)
    {
        scene.triggers = std::vector<dataAccess::SceneTriggerModel>();
        for (auto it = dto->triggers->begin(); it != dto->triggers->end(); ++it)
        {
            dataAccess::SceneTriggerModel trigger;
            oatpp::Object<SceneTriggerDto> triDto = *it;
            if (triDto->id)
                trigger.id = triDto->id;
            if (triDto->sceneId)
                trigger.sceneId = triDto->sceneId;
            if (triDto->thingId)
                trigger.thingId = triDto->thingId;
            if (triDto->type)
                trigger.type = triDto->type;
            if (triDto->params)
                trigger.params = convertToStdMap(triDto->params);
            if (triDto->event)
                trigger.event = triDto->event;
            if (triDto->execMode)
                trigger.execMode = triDto->execMode;
            if (triDto->description)
                trigger.description = triDto->description;
            scene.triggers.push_back(trigger);
        }
    }

    return scene;
}

oatpp::UnorderedMap<oatpp::String, oatpp::String> SceneService::mapToOatppMap(const std::unordered_map<std::string, std::string> &stdMap)
{
    auto oatppMap = oatpp::UnorderedMap<oatpp::String, oatpp::String>::createShared();
    for (const auto &pair : stdMap)
    {
        auto key = oatpp::String(pair.first.c_str());
        auto value = oatpp::String(pair.second.c_str());
        oatppMap[key] = value;
    }
    return oatppMap;
}

oatpp::List<oatpp::UnorderedMap<oatpp::String, oatpp::String>> SceneService::convertToOatppList(const std::list<std::unordered_map<std::string, std::string>> &stdList)
{
    auto oatppList = oatpp::List<oatpp::UnorderedMap<oatpp::String, oatpp::String>>::createShared();
    for (const auto &stdMap : stdList)
    {
        auto dto = mapToOatppMap(stdMap);
        oatppList->push_back(std::move(dto));
    }
    return oatppList;
}

oatpp::Object<SceneDto> SceneService::modelToDto(const dataAccess::SceneModel &model)
{
    auto dto = oatpp::Object<SceneDto>::createShared();
    dto->id = model.id;
    dto->spaceId = model.spaceId;
    dto->spaceName = model.spaceName;
    dto->name = model.name;
    dto->icon = model.icon;
    dto->enable = model.enable;
    dto->description = model.description;
    dto->createDateTime = model.createDateTime;

    return dto;
}

bool SceneService::execute(const int &sceneId, const std::string &execType)
{
    try
    {
        bool enable = dataAccess::SceneDal().getStatus(sceneId);
        if (enable)
        {
            std::set<unsigned int> visitedScenes;
            auto actions = processActions(sceneId, 1, visitedScenes);
            core::SceneExecutor::getInstance().submit(actions);

            dataAccess::SceneExecRecordModel record;
            record.thingId = sceneId;
            record.success = true;
            record.type = execType;
            dataAccess::SceneExecRecordDal().insertData(record);
        }
        return enable;
    }
    catch (const std::exception &e)
    {
        dataAccess::SceneExecRecordModel record;
        record.thingId = sceneId;
        record.success = false;
        record.type = execType;
        dataAccess::SceneExecRecordDal().insertData(record);
        return false;
    }
}

std::vector<dataAccess::SceneTaskAction> SceneService::processActions(const int &sceneId, int level, std::set<unsigned int> &visitedScenes)
{
    dataAccess::InfraredDal infraredDal;
    auto actions = dataAccess::SceneActionDal().getTaskActions(sceneId);
    for (auto &action : actions)
    {
        if (action.execType == smart::global::SMART_DEVICE_ACTION)
        {
            action.command = infraredDal.getCommand(action.thingId, action.ctlAttr);
        }
        else if (action.execType == smart::global::SMART_SCENE_ACTION && action.sceneType == smart::global::SMART_SCENE_EXECUTE)
        {
            if (visitedScenes.count(action.thingId) > 0) // 对场景之间的触发依赖关系进行分析，如果检测到场景之间存在循环依赖，则禁止这些场景同时激活或触发
                throw std::runtime_error("the scene has a circular dependency.");
            else
                visitedScenes.insert(action.thingId);

            if (level < 6) // 设定一个最大嵌套层级，如5层。如果当前嵌套深度达到最大值，则不允许再嵌套新的场景。
            {
                auto nestedScene = processActions(action.thingId, level + 1, visitedScenes);
                action.nestedScene = std::move(nestedScene);
            }
        }
    }
    return actions;
}

oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<SceneDto>>>> SceneService::getScenes()
{
    auto resDto = ResponseDto<oatpp::Vector<oatpp::Object<SceneDto>>>::createShared();
    auto scenes = dataAccess::SceneDal().getData();
    if (scenes.size() > 0)
    {
        resDto->data = oatpp::Vector<oatpp::Object<SceneDto>>::createShared();
        for (auto scene : scenes)
        {
            auto dto = modelToDto(scene);
            resDto->data->push_back(std::move(dto));
        }
    }
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Vector<oatpp::Object<SceneDto>>>> SceneService::getScenesWithNotInclude(const int &sceneId)
{
    auto resDto = ResponseDto<oatpp::Vector<oatpp::Object<SceneDto>>>::createShared();
    auto scenes = dataAccess::SceneDal().getDataWithNotInclude(sceneId);
    if (scenes.size() > 0)
    {
        resDto->data = oatpp::Vector<oatpp::Object<SceneDto>>::createShared();
        for (auto scene : scenes)
        {
            auto dto = modelToDto(scene);
            resDto->data->push_back(std::move(dto));
        }
    }
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Object<SmDevConfigDto>>> SceneService::getSmartDevData()
{
    auto resDto = ResponseDto<oatpp::Object<SmDevConfigDto>>::createShared();
    resDto->data = oatpp::Object<SmDevConfigDto>::createShared();
    resDto->data->smartDevices = oatpp::Vector<oatpp::Object<SmartDevDto>>::createShared();
    resDto->data->smartDevFeats = oatpp::Vector<oatpp::Object<SmDevFeatDto>>::createShared();

    std::set<int> prodSet;
    auto smDevs = dataAccess::DeviceDal().getSmartDeviceOfScene();
    for (auto &smDev : smDevs)
    {
        auto smDevDto = oatpp::Object<SmartDevDto>::createShared();
        smDevDto->devId = smDev.devId;
        smDevDto->devName = smDev.devName;
        smDevDto->categoryId = smDev.categoryId;
        smDevDto->categoryKey = smDev.categoryKey;
        smDevDto->categoryName = smDev.categoryName;
        smDevDto->productId = smDev.productId;
        smDevDto->productName = smDev.productName;
        resDto->data->smartDevices->push_back(smDevDto);

        prodSet.insert(smDev.productId);
    }

    auto smDevFeats = dataAccess::FeatDefDal().getFeatDataOfScene(prodSet);
    for (auto &feat : smDevFeats)
    {
        auto featDto = oatpp::Object<SmDevFeatDto>::createShared();
        featDto->id = feat.id;
        featDto->productId = feat.productId;
        featDto->identifier = feat.identifier;
        featDto->dataType = feat.dataType;
        if (feat.dataSpecs.empty())
        {
            featDto->names = oatpp::UnorderedMap<oatpp::String, oatpp::String>::createShared();
            featDto->specs = oatpp::UnorderedMap<oatpp::String, oatpp::String>::createShared();
            for (auto &map : feat.dataSpecsList)
            {
                std::string name = map["name"];
                featDto->specs[name] = map["value"];
                featDto->names[name] = map["label"];
            }
        }
        else
        {
            featDto->specs = mapToOatppMap(feat.dataSpecs);
        }
        resDto->data->smartDevFeats->push_back(featDto);
    }
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Object<SceneDto>>> SceneService::getSceneById(const int &sceneId)
{
    auto resDto = ResponseDto<oatpp::Object<SceneDto>>::createShared();

    dataAccess::SceneModel scene;
    bool hasData = dataAccess::SceneDal().getDataById(sceneId, scene);

    if (hasData)
    {
        dataAccess::SceneActionDal actionDal;
        dataAccess::SceneTriggerDal triggerDal;
        auto sceDto = oatpp::Object<SceneDto>::createShared();
        sceDto->id = scene.id;
        sceDto->spaceId = scene.spaceId;
        sceDto->name = scene.name;
        sceDto->icon = scene.icon;
        sceDto->enable = scene.enable;
        sceDto->description = scene.description;

        auto actions = actionDal.getData(sceneId);
        if (actions.size() > 0)
        {
            sceDto->actions = oatpp::Vector<oatpp::Object<SceneActionDto>>::createShared();
            for (const auto &action : actions)
            {
                auto actDto = oatpp::Object<SceneActionDto>::createShared();
                actDto->id = action.id;
                actDto->sceneId = action.sceneId;
                actDto->thingId = action.thingId;
                actDto->thingName = action.thingName;
                actDto->type = action.type;
                actDto->params = mapToOatppMap(action.params);
                actDto->enable = action.enable;
                actDto->execMode = action.execMode;
                actDto->delay = action.delay;
                actDto->description = action.description;
                sceDto->actions->push_back(actDto);
            }
        }

        auto triggers = triggerDal.getData(sceneId);
        if (triggers.size() > 0)
        {
            sceDto->triggers = oatpp::Vector<oatpp::Object<SceneTriggerDto>>::createShared();
            for (const auto &trigger : triggers)
            {
                auto trigDto = oatpp::Object<SceneTriggerDto>::createShared();
                trigDto->id = trigger.id;
                trigDto->sceneId = trigger.sceneId;
                trigDto->thingId = trigger.thingId;
                trigDto->thingName = trigger.thingName;
                trigDto->type = trigger.type;
                trigDto->params = mapToOatppMap(trigger.params);
                trigDto->event = trigger.event;
                trigDto->execMode = trigger.execMode;
                trigDto->description = trigger.description;
                sceDto->triggers->push_back(trigDto);
            }
        }

        resDto->data = sceDto;
    }
    resDto->success = hasData;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> SceneService::createScene(const oatpp::Object<SceneDto> &sceneDto)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    auto data = dtoToModel(sceneDto);
    resDto->success = dataAccess::SceneDal().insertData(data);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> SceneService::updateStatus(const int &sceneId, bool enable)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = dataAccess::SceneDal().updateStatus(sceneId, enable);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> SceneService::updateScene(const oatpp::Object<SceneDto> &sceDto)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    auto data = dtoToModel(sceDto);
    resDto->success = dataAccess::SceneDal().updateData(data);
    resDto->data = resDto->success;
    return resDto;
}

oatpp::Object<ResponseDto<oatpp::Boolean>> SceneService::deleteScene(const int &sceneId)
{
    auto resDto = ResponseDto<oatpp::Boolean>::createShared();
    resDto->success = dataAccess::SceneDal().deleteData(sceneId);
    resDto->data = resDto->success;
    return resDto;
}

std::vector<unsigned int> SceneService::retrieveSceneForTrigger(const unsigned int &deviceId, const std::string &attrName)
{
    return dataAccess::SceneTriggerDal().retrieveSceneForTrigger(deviceId, attrName);
}