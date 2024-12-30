#ifndef System_Controller_hpp
#define System_Controller_hpp

#include <fcntl.h>
#include <unistd.h>
#include <sys/sendfile.h>
#include <sys/stat.h>

#include "BaseController.hpp"
#include "oatpp/core/data/resource/File.hpp"
#include "oatpp/core/data/stream/FileStream.hpp"
#include "oatpp/web/protocol/http/outgoing/StreamingBody.hpp"

#include "SystemService.hpp"
#include "Env.hpp"

#include OATPP_CODEGEN_BEGIN(ApiController)

class SystemController : public BaseController
{
public:
    SystemController() {}

    ~SystemController() {}

private:
    void copyFile(const std::string &sourcePath, const std::string &destinationPath)
    {
        int source = open(sourcePath.c_str(), O_RDONLY, 0);
        int dest = open(destinationPath.c_str(), O_WRONLY | O_CREAT, 0644);

        if (source == -1 || dest == -1)
        {
            throw std::runtime_error("Failed to open source or destination file.");
        }

        // 获取文件大小
        off_t fileSize = lseek(source, 0, SEEK_END);
        lseek(source, 0, SEEK_SET);

        // 使用 sendfile 复制文件
        if (sendfile(dest, source, nullptr, fileSize) == -1)
        {
            close(source);
            close(dest);
            throw std::runtime_error("Failed to copy file using sendfile.");
        }

        close(source);
        close(dest);
    }

    void createDirectoryIfNotExists(const std::string &path)
    {
        struct stat info;

        if (stat(path.c_str(), &info) != 0) // 判断目录是否存在
        {
            if (mkdir(path.c_str(), 0777) == 0) // 目录不存在，创建目录
                return;
            throw std::runtime_error("Error creating directory: " + path);
        }
        else if (info.st_mode & S_IFDIR) // 目录已存在
            return;

        // 路径存在但不是目录
        throw std::runtime_error("Path exists but is not a directory:" + path);
    }

    void executeUpgradeScript(const std::string &installPath,
                              const std::string &upgradePath,
                              const std::string &upgradeFileName,
                              const std::string &serviceName,
                              const std::string &adminWebDir)
    {
        // 构建命令字符串，传递参数给脚本
        std::string command = installPath + "upgrade.sh " + installPath + " " + upgradePath + " " + upgradeFileName + " " + serviceName + "" + " " + adminWebDir + "";
        std::ofstream logFile(smart::global::Env::getInstallPath() + "log.txt", std::ios::app);
        try
        {
            std::string output = exec(command.c_str());
            logFile << "Script output:\n"
                    << output << std::endl;
        }
        catch (const std::exception &e)
        {
            logFile << "Error executing script: " << e.what() << std::endl;
        }
    }

    std::string exec(const char *cmd)
    {
        std::array<char, 128> buffer;
        std::string result;
        std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd, "r"), pclose);
        if (!pipe)
        {
            throw std::runtime_error("popen() failed!");
        }
        while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr)
        {
            result += buffer.data();
        }
        return result;
    }

public:
    ENDPOINT("GET", "/api/system/version", getVersion)
    {
        auto resDto = oatpp::Object<ResponseDto<oatpp::String>>::createShared();
        try
        {
            auto config = smart::global::Env::getConfig();
            resDto->data = config["version"].get<std::string>();
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << '\n';
            resDto->success = false;
            resDto->message = e.what();
        }
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("POST", "/api/system/upgrade", systemUpgrage, REQUEST(std::shared_ptr<IncomingRequest>, request))
    {
        auto resDto = oatpp::Object<ResponseDto<oatpp::String>>::createShared();
        resDto->data = nullptr;
        try
        {
            auto config = smart::global::Env::getConfig();
            std::string adminWebDir = config["upgrade"]["adminWebDir"];
            std::string tmpDir = config["upgrade"]["tmpDir"];
            std::string fileName = config["upgrade"]["fileName"];
            // 1. 创建临时升级文件
            createDirectoryIfNotExists(tmpDir);
            std::string path(tmpDir);
            path.append(fileName);
            oatpp::data::stream::FileOutputStream fileOutputStream(path.c_str());
            request->transferBodyToStream(&fileOutputStream);

            // 2. 调用升级脚本
            std::string installPath = smart::global::Env::getInstallPath();
            std::string systemedServiceName = config["upgrade"]["systemedServiceName"];
            executeUpgradeScript(installPath, tmpDir, fileName, systemedServiceName, adminWebDir);

            return createDtoResponse(Status::CODE_200, resDto);
        }
        catch (const std::exception &e)
        {
            return createResponse(Status::CODE_500);
        }
    }

    ENDPOINT("GET", "/api/system/recovery-factory-setting", recoveryFactorySetting)
    {
        auto resDto = SystemService().recoveryFactorySetting();
        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/system/data-backup", dataBackup, REQUEST(std::shared_ptr<IncomingRequest>, request))
    {
        auto resDto = oatpp::Object<ResponseDto<oatpp::String>>::createShared();
        try
        {
            auto config = smart::global::Env::getConfig();
            std::string backTmpDir = config["upgrade"]["backupTmpDir"];
            std::time_t timestamp = std::time(nullptr);
            std::string fileName = "back_" + std::to_string(timestamp) + ".db";
            std::string destPath = backTmpDir + fileName;
            createDirectoryIfNotExists(backTmpDir);
            copyFile(dataAccess::DATABASE_NAME, destPath);
            resDto->data = fileName;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << std::endl;
            resDto->data = nullptr;
            resDto->success = false;
            resDto->message = e.what();
        }

        return createDtoResponse(Status::CODE_200, resDto);
    }

    ENDPOINT("GET", "/api/system/download/{fileName}", downloadFile, PATH(String, fileName))
    {
        try
        {
            auto config = smart::global::Env::getConfig();
            std::string backTmpDir = config["upgrade"]["backupTmpDir"];

            std::string filePath = backTmpDir + fileName;
            auto body = std::make_shared<oatpp::web::protocol::http::outgoing::StreamingBody>(
                oatpp::data::resource::File(filePath).openInputStream());

            // delete the temporary data backup file and allow it to downloaded only once

            std::string path = filePath;
            std::remove(filePath.c_str());

            auto response = OutgoingResponse::createShared(Status::CODE_200, body);
            response->putHeader("Content-Disposition", "attachment; filename=\"backup.db\"");
            response->putHeader("Content-Type", "application/x-sqlite3");
            return response;
        }
        catch (const std::exception &e)
        {
            auto resDto = oatpp::Object<ResponseDto<oatpp::String>>::createShared();
            resDto->data = nullptr;
            resDto->success = false;
            resDto->message = e.what();
            return createDtoResponse(Status::CODE_200, resDto);
        }
    }

    ENDPOINT("POST", "/api/system/recovery-data", recoveryData, REQUEST(std::shared_ptr<IncomingRequest>, request))
    {
        auto resDto = oatpp::Object<ResponseDto<oatpp::String>>::createShared();
        try
        {
            oatpp::data::stream::FileOutputStream fileOutputStream(dataAccess::DATABASE_NAME.c_str());
            request->transferBodyToStream(&fileOutputStream);
            resDto->data = nullptr;
        }
        catch (const std::exception &e)
        {
            std::cerr << e.what() << std::endl;
            resDto->message = e.what();
            resDto->success = false;
        }
        return createDtoResponse(Status::CODE_200, resDto);
    }
};

#include OATPP_CODEGEN_END(ApiController)

#endif