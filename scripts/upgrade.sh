#!/bin/bash

# 从脚本参数获取路径
INSTALL_PATH=$1
UPGRADE_PATH=$2
UPGRADE_FILE_NAME=$3
SERVICE_NAME=$4

tmpDir="/tmp"
# 检查是否提供了所有参数
if [ -z "$INSTALL_PATH" ] || [ -z "$UPGRADE_PATH" ] || [ -z "$UPGRADE_FILE_NAME" ] || [ -z "$SERVICE_NAME" ]; then
    echo "Usage: $0 <install_path> <upgrade_path> <upgrade_file_name> <service_name>"
    exit 1
fi

if [ -e "$tmpDir" ]; then
    echo "$tmpDir exists and can be backed up."
else
    echo "$tmpDir does not exists and cannot be backed up."
fi

# 延时 1 秒（或 1s）
echo "Waiting for 1 seconds before backup..."
sleep 1

# 停止服务
#echo "Stopping service: $SERVICE_NAME"
#sudo systemctl stop $SERVICE_NAME

echo "upgrade file name is $UPGRADE_FILE_NAME"

file_name="$(date +%Y%m%d)_$(echo $RANDOM | md5sum | head -c 8)"
TMP_BACKUP_PATH="${tmpDir}/_backup_${file_name}"
BACKUP_PATH="${INSTALL_PATH}_backup/"

rm -rf $BACKUP_PATH

# 先备份到临时文件目录
echo "Backing up existing tmp files to $TMP_BACKUP_PATH..."
rm -rf $TMP_BACKUP_PATH
cp -r $INSTALL_PATH $TMP_BACKUP_PATH

# 从临时文件备份到安装目录下的备份文件目录
echo "Backing up existing files to $BACKUP_PATH..."
cp -r $TMP_BACKUP_PATH $BACKUP_PATH

# 备份完成, 临时文件目录
rm -rf $TMP_BACKUP_PATH

# 覆盖安装文件
#echo "Copying new files from $UPGRADE_PATH to $INSTALL_PATH..."
#cp -r $UPGRADE_PATH* $INSTALL_PATH

# 解压到安装文件
echo "tar files from $UPGRADE_PATH$UPGRADE_FILE_NAME to $INSTALL_PATH..."
#tar -xzvf $UPGRADE_PATH -C $INSTALL_PATH
cd $UPGRADE_PATH
echo "current path $UPGRADE_PATH"
tar -xzvf $UPGRADE_FILE_NAME -C $INSTALL_PATH

# 设置文件权限（如果需要）
chmod +x ${INSTALL_PATH}/*

# 重新启动服务
echo "Restarting service: $SERVICE_NAME"
sudo systemctl restart $SERVICE_NAME

echo "Upgrade completed."
