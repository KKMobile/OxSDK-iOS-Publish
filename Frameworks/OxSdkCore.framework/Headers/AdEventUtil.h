//
//  AdEventUtil.h
//  SwithMediationDemo
//
//  Created by Rober on 2022/4/14.
//

#import <Foundation/Foundation.h>
#import "OxAdSdkManager.h"
#import "OxAdShowLimitation.h"
#import "OxAdParams.h"
#import "OxPlacementParams.h"

@class UrlParamsBean;
@class OxAdParams, OxPlacementParams;
@class GADResponseInfo;

NS_ASSUME_NONNULL_BEGIN
@interface AdEventUtil : NSObject
+ (void)logCustomNetworkImpressionRevenue:(double)revenue adParams:(OxAdParams *)adParams;
+ (void)trackAdAdapterBidEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdAdapterBidSuccessEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams revenue:(double)revenue;
+ (void)trackAdAdapterBidFailedEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams error:(NSString *)error;

+ (void)logMaxImpressionRevenueWithAd:(MAAd *)ad mAdEventParams:(OxAdParams *)mAdEventParams;
+ (void)logAdmobImpressionRevenueWithAd:(GADAdValue *)advalue adNetwork:(NSString *)adNetwork AdEventParams:(OxAdParams *)mAdEventParams;
+ (void)logAdmobImpressionRevenueWithAd:(GADAdValue *)advalue responseInfo:(nullable GADResponseInfo *)responseInfo AdEventParams:(OxAdParams *)mAdEventParams;

// uservalue
+ (void)logAdUserValueError:(NSString *)error;
+ (void)logAdUserValueError:(NSString *)error type:(AdUserValueErrorType)type;
+ (void)logAdUserValue:(NSString *)adUnitId count:(NSInteger)count value:(float)value isNewPeriod:(BOOL)isNewPeriod;
+ (void)logAdUserValueSegment:(NSString *)adUnitId value:(float)value factor:(float)factor segmentValue:(NSString *)segmentValue;
+ (void)logAdUserValueNoSegment:(NSString *)adUnitId value:(float)value factor:(float)factor;
+ (void)logAdSegment:(NSDictionary *)segmentMap;


+ (void)trackAdEventByKey:(nonnull NSString *)key paramDic:(nullable NSDictionary *)params;

/// 客户端打点
+ (void)trackClientEvent:(NSString *)eventName params:(nullable NSDictionary *)params;
+ (void)trackStartInitSdkEvent:(NSString *)networkName;
+ (void)trackEndInitSdkEvent:(NSString *)networkName duration:(long long)initSdkDuration isSuccess:(BOOL)isSuccess error:(nullable NSString *)error isInstallWebView:(BOOL)isInstallWebView;
+ (void)trackStartInitConfigEvent:(NSString *)platform;
+ (void)trackEndInitConfigEvent:(long long)initSdkDuration
                                 version:(NSString *)version
                            configSource:(NSString *)configSource
                                   error:(nullable NSString *)error
                               isSuccess:(BOOL)isSuccess;
+ (void)trackEndInitConfigEvent:(long long)initSdkDuration
                                 version:(NSString *)version
                            configSource:(NSString *)configSource
                                   error:(nullable NSString *)error
                               isSuccess:(BOOL)isSuccess
                                traceId:(nullable NSString *)traceId;
+ (void)trackInitConfigStageEventWithTraceId:(nullable NSString *)traceId
                                      stage:(NSString *)stage
                              durationMillis:(long long)durationMillis;
/// 远程广告配置 JSON 解析失败
+ (void)trackConfigRemoteParseFailed:(nullable NSString *)error;
/// 本地广告配置 JSON 解析失败（SP/Bundle 均不可用时）
+ (void)trackConfigLocalParseFailed:(nullable NSString *)error;
+ (void)trackConfigVersionStateEventWithDefaultVersion:(nullable NSString *)defaultVersion
                                       segmentVersion:(nullable NSString *)segmentVersion
                                        remoteVersion:(nullable NSString *)remoteVersion
                                        configSource:(nullable NSString *)configSource
                                        changeReason:(nullable NSString *)changeReason
                                    triggerRuleType:(nullable NSString *)triggerRuleType;
+ (void)trackAdjustAttributionStateEvent:(NSString *)state
                                  source:(NSString *)source
                               timestamp:(long long)timestamp
                       durationMillis:(long long)durationMillis
                              channel:(nullable NSString *)channel
                             campaign:(nullable NSString *)campaign;
+ (void)trackConfigChangeEvent:(OxPlacementParams *)params oldID:(nullable NSString *)oldID newID:(nullable NSString *)newID;
+ (void)trackGetInstallDaysErrorLog:(nullable NSString *)error;
+ (void)trackDeepLinkEventWithAdFormat:(NSString *)adFormat bean:(nullable UrlParamsBean *)bean url:(nullable NSString *)url;
+ (void)trackCrashOrANREvent:(NSString *)errorType error:(nullable NSString *)error;
+ (void)trackExceptionFallbackEvent:(nullable NSString *)exceptionPoint
                       exceptionType:(nullable NSString *)exceptionType
                              reason:(nullable NSString *)reason
                      fallbackAction:(nullable NSString *)fallbackAction;


+ (void)trackAdRequestEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag;
+ (void)trackAdRequestEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag loadState:(NSString *)loadState isReload:(BOOL)isReload;
+ (void)trackAdAdapterRequestEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestNumber:(NSInteger)requestNumber requestTag:(long long)requestTag floorPrice:(NSString *)floorPrice jumpHeightPer:(float)jumpHeightPer;


+ (void)trackAdLoadedEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement loadedDuration:(double)loadedDuration  requestTag:(long long)requestTag ad:(nullable id)ad;
+ (void)trackAdAdapterLoadedEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement loadedDuration:(double)loadedDuration  requestTag:(long long)requestTag ad:(nullable id)ad;

+ (void)trackAdLoadFailedEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement error:(NSString *)error failedDuration:(double)failedDuration requestTag:(long long)requestTag;
+ (void)trackAdAdapterLoadFailedEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement error:(NSString *)error failedDuration:(double)failedDuration requestTag:(long long)requestTag;

+ (void)trackAdShowEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement limitation:(NSString *)limitation adStatus:(NSString *)adStatus showFailedDuration:(double)showFailedDuration isReady:(BOOL)isReady requestTag:(long long)requestTag;

+ (void)trackAdShowingEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement networkNamee:(nullable NSString *) networkName creativeId:(nullable NSString *)creativeId requestTag:(long long)requestTag;

+ (void)trackAdMemoryLimitedEvent:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag;

+ (void)trackAdImpressionEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag ad:(nullable id)ad;
+ (void)trackAdAdapterImpressionEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag adTag:(long long)adTag ad:(nullable id)ad;

+ (void)trackAdShowFailedEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag ad:(nullable id)ad  error:(NSString *)error failedDuration:(double)failedDuration;
+ (void)trackAdAdapterShowFailedEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag adTag:(long long)adTag ad:(nullable id)ad  error:(NSString *)error failedDuration:(double)failedDuration;

+ (void)trackAdClickEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag ad:(nullable id)ad;
+ (void)trackAdAdapterClickEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag adTag:(long long)adTag ad:(nullable id)ad;
+ (void)trackAdCloseEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag ad:(nullable id)ad showingDuration:(double)showingDuration;
+ (void)trackAdapterCloseEventAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag adTag:(long long)adTag ad:(nullable id)ad showingDuration:(double)showingDuration;

+ (void)trackAdGottenCreditAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag ad:(nullable id)ad;
+ (void)trackAdAdapterGottenCreditAdformat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag adTag:(long long)adTag ad:(nullable id)ad;


+ (void)trackListenerInterruptEvent:(NSString *)eventName adFormat:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag error:(NSString *)error;

+ (void)trackDeleteExpireAdEvent:(NSString *)adFormat adUnitId:(NSString *)adUnitId placement:(NSString *)placement requestTag:(long long)requestTag deleteSize:(NSInteger)deleteSize cacheSize:(NSInteger)cacheSize;
+ (void)trackReplaceAdEventAdformat:(NSString *)adFormat oldAdUnitId:(NSString *)oldAdUnitId newAdUnitId:(NSString *)newAdUnitId oldValue:(double)oldValue newValue:(long long)newValue tag:(long long)tag cacheModel:(NSString *)cacheModel cacheAdSize:(NSInteger)cacheAdSize;

+ (void)trackAdCloseDestroyEventTest:(NSString *)adUnitId;

+ (void)trackAdLoadModeEvent:(OxPlacementParams *)params mode:(NSString *)mode ids:(NSString *)ids;
+ (void)trackAdRequestEvent:(OxPlacementParams *)parmas;
+ (void)trackSkipAdRequestEvent:(OxPlacementParams *)params;
+ (void)trackAdLoadedEvent:(OxPlacementParams *)parmas adParams:(OxAdParams *)adParams;
+ (void)trackAdLoadFailedEvent:(OxPlacementParams *)parmas adParams:(nullable OxAdParams *)adParams;
+ (void)trackAdShowEvent:(OxPlacementParams *)params limitation:(nullable NSString *)limitation;
+ (void)trackAdMemoryLimitedEvent:(OxPlacementParams *)params;
+ (void)trackListenerInterruptEvent:(OxPlacementParams *)parmas eventName:(NSString *)eventName errorMsg:(NSString *)errorMsg;
+ (void)trackAdShowingEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackBannerShowStateEvent:(OxPlacementParams *)params
                          adParams:(nullable OxAdParams *)adParams
                            reason:(NSString *)reason
                   currentShowType:(NSString *)currentShowType
                        shouldShow:(BOOL)shouldShow
                      hasContainer:(BOOL)hasContainer
                      hasShowingAd:(BOOL)hasShowingAd
                       bannerReady:(BOOL)bannerReady
                      adapterReady:(BOOL)adapterReady;
+ (void)trackAdImpressionEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdShowFailedEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdClickEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdCloseEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdGottenCredit:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackSkipAdAdapterRequestEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdapterRequestEvent:(OxPlacementParams *)parmas adParams:(OxAdParams *)adParams;
+ (void)trackApsLoadRequestEvent:(OxPlacementParams *)parmas adParams:(OxAdParams *)adParams;
+ (void)trackApsLoadFinishEvent:(OxPlacementParams *)parmas adParams:(OxAdParams *)adParams;
+ (void)trackAdAdapterLoadedEvent:(OxPlacementParams *)parmas adParams:(OxAdParams *)adParams;
+ (void)trackAdAdapterLoadFailedEvent:(OxPlacementParams *)parmas adParams:(OxAdParams *)adParams;
+ (void)trackAdAdapterImpressionEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdAdapterShowFailedEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdAdapterClickEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdAdapterCloseEvent:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackAdAdapterGottenCredit:(OxPlacementParams *)params adParams:(OxAdParams *)adParams;
+ (void)trackDeleteExpireAdEvent:(OxPlacementParams *)parmas deleteSize:(NSInteger)deleteSize cacheSize:(NSInteger)cacheSize;
+ (void)trackReplaceAdEvent:(OxPlacementParams *)params oldAdUnitId:(NSString *)oldAdUnitId newAdUnitId:(nullable NSString *)newAdUnitId oldValue:(double)oldValue newValue:(double)newValue cacheModel:(NSString *)cacheModel cacheAdSize:(NSInteger)cacheAdSize;

+ (int)getFrequencyOfEvent:(CountedEvents)event;
+ (void)countEventIfShould:(NSString *)name;
+ (NSString *)getShortString:(NSString *)longStr;

+ (void)trackSkipAdShowEvent:(OxPlacementParams *)params;
@end

NS_ASSUME_NONNULL_END
