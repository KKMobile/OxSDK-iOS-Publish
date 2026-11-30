# CocoaPods 发布校验

当前 Xcode 的 iOS Simulator SDK 最低支持 iOS 15。CocoaPods 1.16.2
生成的依赖 target 仍会保留第三方 podspec 中的 iOS 9/12，导致编译校验失败。
仅设置 `OxSdkCore.podspec` 的 `deployment_target` 不会覆盖这些依赖。

在仓库根目录执行以下命令，仅校验，不发布：

```sh
XCODE_XCCONFIG_FILE="$PWD/scripts/pod_validation.xcconfig" \
  pod spec lint OxSdkCore.podspec \
  --private --allow-warnings \
  --sources='git@github.com:KKMobile/MavlArsenal.git,https://cdn.cocoapods.org/' \
  --verbose
```

发布到私有 specs 仓库时，同样为原命令增加此环境变量：

```sh
XCODE_XCCONFIG_FILE="$PWD/scripts/pod_validation.xcconfig" \
  pod repo push ox-arsenal-specs OxSdkCore.podspec \
  --use-json --allow-warnings --no-overwrite \
  --sources='git@github.com:KKMobile/MavlArsenal.git,https://cdn.cocoapods.org/' \
  --verbose
```

`XCODE_XCCONFIG_FILE` 是 `xcodebuild` 支持的环境变量，会将配置应用于
此次构建的所有 target，包括依赖和资源 bundle。命令前的赋值仅影响该命令
及其子进程，完整编译和导入校验仍会执行。无需修改第三方 podspec、
CocoaPods 安装或已经发布的 Git tag。此配置适用于本仓库的 iOS 15 发布校验；
如果将来最低系统版本提高，请同步更新配置。

若使用交互式 Trunk 发布脚本，可执行：

```sh
XCODE_XCCONFIG_FILE="$PWD/scripts/pod_validation.xcconfig" ./pod_push.sh
```
