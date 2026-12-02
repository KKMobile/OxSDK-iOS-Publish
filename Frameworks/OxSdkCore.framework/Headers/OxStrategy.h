//
//  OxStrategy.h
//  OxSdkCore
//

#import <Foundation/Foundation.h>

@class AdHelperConfigManager, AdUnitBaseConfig, OxAdParams, OxPlacementParams;

@protocol AdDelegate;
@protocol AdInternalListener;

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, OxStrategyLoadType) {
    OxStrategyLoadTypeCloseReload = 0,
    OxStrategyLoadTypeShowFailReload,
    OxStrategyLoadTypeFailReload,
    OxStrategyLoadTypeNetworkReload,
};

@interface OxStrategy : NSObject

- (void)setAdUnitBaseConfig:(nullable AdUnitBaseConfig *)adUnitConfig;

- (void)canReloadWithConfigManager:(AdHelperConfigManager *)configManager
                          loadType:(OxStrategyLoadType)loadType
                        isNotMaxAd:(BOOL)isNotMaxAd
                      loadAdAction:(dispatch_block_t)loadAdAction
                           isReady:(BOOL)isReady;

/// 与 Android tryScheduleFailureReload 对齐：只有实际安排重试才返回 YES。
- (BOOL)tryScheduleFailureReload:(nullable AdHelperConfigManager *)configManager
                     isNotMaxAd:(BOOL)isNotMaxAd
                   loadAdAction:(dispatch_block_t)loadAdAction;

/// YES 表示已安排失败重试；NO 表示本次失败应结束加载，不再等待重试。
- (BOOL)scheduleLoadFailureRetryWithConfigManager:(nullable AdHelperConfigManager *)configManager
                                     isNotMaxAd:(BOOL)isNotMaxAd
                                   loadAdAction:(dispatch_block_t)loadAdAction;

- (BOOL)canNotLoadAdWithConfigManager:(AdHelperConfigManager *)configManager
                             listener:(nullable id<AdDelegate>)listener;

- (BOOL)canNotShowAdWithPlacementParams:(OxPlacementParams *)placementParams
                               adParams:(nullable OxAdParams *)adParams
                                adIsReady:(BOOL)adIsReady
                                 listener:(nullable id<AdDelegate>)listener
                     adInternalListener:(nullable id<AdInternalListener>)adInternalListener;

- (void)clientInvokingShowAdWithLimitation:(nullable NSString *)limitation
                          placementParams:(OxPlacementParams *)placementParams
                                  isReady:(BOOL)isReady;

- (BOOL)canNotShowBackupAd:(OxPlacementParams *)placementParams
                 adIsReady:(BOOL)adIsReady
                  listener:(nullable id<AdDelegate>)listener
        adInternalListener:(nullable id<AdInternalListener>)adInternalListener;
/// 格式阈值、广告位阈值任一个命中就限制；不产生事件或回调。
- (BOOL)isMemoryLimited:(OxPlacementParams *)placementParams;
/// 内嵌广告使用：仅上报内存限制，不触发展示失败回调。
- (BOOL)trackMemoryLimitIfReached:(OxPlacementParams *)placementParams;
- (BOOL)isShowAllowed:(OxPlacementParams *)placementParams;
- (void)populateShowFrequencyInfo:(OxPlacementParams *)placementParams;
- (void)recordAdClosed;
- (void)recordAdClosed:(long long)closeTime;
- (void)onFullScreenAdClosed:(long long)closeTime;

- (void)resetRetry;
- (void)destroy;

@end

NS_ASSUME_NONNULL_END
