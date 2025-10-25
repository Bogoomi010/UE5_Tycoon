// Fill out your copyright notice in the Description page of Project Settings.
#include "PubTycoonGameMode.h"
#include "Kismet/GameplayStaticsTypes.h"
#include "Engine/GameInstance.h"
#include "EconomySubsystem.h"

void APubTycoonGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (UGameInstance* GI = GetGameInstance())
	{
		if (UEconomySubsystem* Eco = GI->GetSubsystem<UEconomySubsystem>())
		{
			// 첫날 자동 시작
			Eco->StartDay();
		}
	}
}
