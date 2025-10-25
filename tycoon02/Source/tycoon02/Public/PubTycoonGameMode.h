// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PubTycoonGameMode.generated.h"

UCLASS()
class TYCOON02_API APubTycoonGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APubTycoonGameMode() {}

	virtual void BeginPlay() override;
};
