#pragma once
#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "EconomySubsystem.generated.h"

UENUM(BlueprintType)
enum class EDayPhase : uint8
{
	Closed      UMETA(DisplayName = "Closed"),
	Open        UMETA(DisplayName = "Open"),
	Settlement  UMETA(DisplayName = "Settlement"),
	Investment  UMETA(DisplayName = "Investment")
};

USTRUCT(BlueprintType)
struct FDailySettlement
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly) int32 Sales = 0;
	UPROPERTY(BlueprintReadOnly) int32 COGS = 0;   // 매출원가
	UPROPERTY(BlueprintReadOnly) int32 Labor = 0;  // 인건비
	UPROPERTY(BlueprintReadOnly) int32 OPEX = 0;  // 시설비/기타
	UPROPERTY(BlueprintReadOnly) int32 Tax = 0;
	UPROPERTY(BlueprintReadOnly) int32 Interest = 0;
	UPROPERTY(BlueprintReadOnly) int32 NetIncome = 0;
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDayTimeChanged, float, Progress01);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnDayPhaseChanged, EDayPhase, NewPhase);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSettlementReady, const FDailySettlement&, Report);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSalesUpdated, int32, CurrentSales);


UCLASS()
class TYCOON02_API UEconomySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	// 서브시스템 수명주기
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	// 상태
	UPROPERTY(BlueprintReadOnly)
	EDayPhase DayPhase = EDayPhase::Closed;

	// 델리게이트: 블루프린트 바인딩용
	UPROPERTY(BlueprintAssignable) FOnDayPhaseChanged	OnDayPhaseChanged;
	UPROPERTY(BlueprintAssignable) FOnSettlementReady	OnSettlementReady;
	UPROPERTY(BlueprintAssignable) FOnSalesUpdated		OnSalesUpdated;
	UPROPERTY(BlueprintAssignable) FOnDayTimeChanged	OnDayTimeChanged;

	// 블루프린트에서 호출 가능
	UFUNCTION(BlueprintCallable) void StartDay();
	UFUNCTION(BlueprintCallable) void EndDay();
	UFUNCTION(BlueprintCallable) void EnterInvestmentPhase();
	UFUNCTION(BlueprintCallable) bool ApplyInvestment(int32 InvestmentId); // 간단 버전

	// 영업 중 주문 유입
	UFUNCTION(BlueprintCallable) void OnIncomingOrders(int32 OrdersThisMinute);

	// 저장/로드(옵션)
	UFUNCTION(BlueprintCallable) void Save();
	UFUNCTION(BlueprintCallable) void Load();

	/** 0~1 진행률 */
	UFUNCTION(BlueprintPure) float GetDayProgress01() const { return (DayDurationSeconds > 0.f) ? ElapsedSeconds / DayDurationSeconds : 0.f; }
	/** 남은 시간 "MM:SS" */
	UFUNCTION(BlueprintPure) FText GetRemainingTimeText() const;

	/** 하루 길이(초). 8분 = 480초 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Day")
	float DayDurationSeconds = 480.f;

	/** 경과/잔여(초) */
	UPROPERTY(BlueprintReadOnly, Category = "Day")
	float ElapsedSeconds = 0.f;

	UPROPERTY(BlueprintReadOnly, Category = "Day")
	float RemainingSeconds = 0.f;

private:
	// 내부 누적치
	int32 Cash = 10000;        // 금고 잔액(예시)
	int32 TodaySales = 0;      // 매출
	int32 TodayCOGS = 0;      // 원가
	int32 TodayLabor = 0;      // 인건비
	int32 TodayOPEX = 0;      // 기타
	int32 TodayTax = 0;
	int32 TodayInterest = 0;

	// 내부 유틸
	void SetPhase(EDayPhase NewPhase);
	void RunSettlement();

	// 추가: 하루 타이머
	void TickDay();
	FTimerHandle DayTickHandle;
	bool bDayActive = false;
};