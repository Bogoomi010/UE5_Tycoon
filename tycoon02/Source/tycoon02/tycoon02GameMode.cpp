// Copyright Epic Games, Inc. All Rights Reserved.

#include "tycoon02GameMode.h"
#include "tycoon02PlayerController.h"
#include "tycoon02Character.h"
#include "UObject/ConstructorHelpers.h"

Atycoon02GameMode::Atycoon02GameMode()
{
	// use our custom PlayerController class
	PlayerControllerClass = Atycoon02PlayerController::StaticClass();

	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownCharacter"));
	if (PlayerPawnBPClass.Class != nullptr)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}

	// set default controller to our Blueprinted controller
	static ConstructorHelpers::FClassFinder<APlayerController> PlayerControllerBPClass(TEXT("/Game/TopDown/Blueprints/BP_TopDownPlayerController"));
	if(PlayerControllerBPClass.Class != NULL)
	{
		PlayerControllerClass = PlayerControllerBPClass.Class;
	}
}