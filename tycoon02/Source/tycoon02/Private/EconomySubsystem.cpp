#include "EconomySubsystem.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "TimerManager.h"

void UEconomySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	// 초기화 로직(데이터 로드 등)
}

void UEconomySubsystem::Deinitialize()
{
	// 타이머 정리
	if (UWorld* W = GetWorld())
	{
		W->GetTimerManager().ClearTimer(DayTickHandle);
	}
	Super::Deinitialize();
}

void UEconomySubsystem::SetPhase(EDayPhase NewPhase)
{
	DayPhase = NewPhase;
	OnDayPhaseChanged.Broadcast(DayPhase);
}

void UEconomySubsystem::StartDay()
{
	// 하루 누적치 초기화
	TodaySales = TodayCOGS = TodayLabor = TodayOPEX = TodayTax = TodayInterest = 0;

	// 시간 초기화
	ElapsedSeconds = 0.f;
	RemainingSeconds = DayDurationSeconds;
	bDayActive = true;

	SetPhase(EDayPhase::Open);

	if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, TEXT("Start Day!!"));

	// 1초 단위 틱 (더 부드럽게 원하면 0.1f 같은 짧은 간격도 가능)
	if (UWorld* W = GetWorld())
	{
		W->GetTimerManager().ClearTimer(DayTickHandle);
		W->GetTimerManager().SetTimer(DayTickHandle, this, &UEconomySubsystem::TickDay, 1.0f, true);
	}

	// 첫 프레임에도 HUD 갱신
	OnDayTimeChanged.Broadcast(GetDayProgress01());
}

void UEconomySubsystem::TickDay()
{
	if (!bDayActive || DayPhase != EDayPhase::Open)
		return;

	ElapsedSeconds += 1.0f;
	ElapsedSeconds = FMath::Min(ElapsedSeconds, DayDurationSeconds);
	RemainingSeconds = FMath::Max(0.f, DayDurationSeconds - ElapsedSeconds);

	const float ReverseProgress = 1.0f - (ElapsedSeconds / DayDurationSeconds);
	OnDayTimeChanged.Broadcast(ReverseProgress);

	if (ElapsedSeconds >= DayDurationSeconds)
	{
		EndDay();
	}
}


void UEconomySubsystem::EndDay()
{
	if (DayPhase != EDayPhase::Open) return;

	bDayActive = false;

	if (UWorld* W = GetWorld())
	{
		W->GetTimerManager().ClearTimer(DayTickHandle);
	}

	SetPhase(EDayPhase::Closed);
	RunSettlement();
}

void UEconomySubsystem::RunSettlement()
{
	const int32 GrossProfit = TodaySales - TodayCOGS;
	const int32 OperatingIncome = GrossProfit - TodayLabor - TodayOPEX;
	TodayTax = FMath::Max(0, FMath::FloorToInt(OperatingIncome * 0.1f)); // 10% 가정
	const int32 NetIncome = OperatingIncome - TodayTax - TodayInterest;
	Cash += NetIncome;

	FDailySettlement Report;
	Report.Sales = TodaySales;
	Report.COGS = TodayCOGS;
	Report.Labor = TodayLabor;
	Report.OPEX = TodayOPEX;
	Report.Tax = TodayTax;
	Report.Interest = TodayInterest;
	Report.NetIncome = NetIncome;

	SetPhase(EDayPhase::Settlement);
	OnSettlementReady.Broadcast(Report);
}

void UEconomySubsystem::EnterInvestmentPhase()
{
	if (DayPhase != EDayPhase::Settlement) return;
	SetPhase(EDayPhase::Investment);
}

bool UEconomySubsystem::ApplyInvestment(int32 InvestmentId)
{
	if (DayPhase != EDayPhase::Investment) return false;

	const int32 Cost = 1000;
	if (Cash < Cost) return false;
	Cash -= Cost;

	// TODO: DataTable 조회해서 효과 적용
	return true;
}

void UEconomySubsystem::OnIncomingOrders(int32 OrdersThisMinute)
{
	if (DayPhase != EDayPhase::Open) return;

	const int32 CapacityPerMinute = 20; // 임시
	const int32 Served = FMath::Min(OrdersThisMinute, CapacityPerMinute);
	const int32 Lost = FMath::Max(0, OrdersThisMinute - CapacityPerMinute);

	const int32 PricePerOrder = 20;
	const int32 CostPerOrder = 8;

	TodaySales += Served * PricePerOrder;
	TodayCOGS += Served * CostPerOrder;

	OnSalesUpdated.Broadcast(TodaySales);
}

FText UEconomySubsystem::GetRemainingTimeText() const
{
	int32 Sec = FMath::Max(0, FMath::FloorToInt(RemainingSeconds));
	const int32 Min = Sec / 60;
	Sec = Sec % 60;
	return FText::FromString(FString::Printf(TEXT("%02d:%02d"), Min, Sec));
}

void UEconomySubsystem::Save() { /* USaveGame 직렬화 구현 */ }
void UEconomySubsystem::Load() { /* USaveGame 역직렬화 구현 */ }
