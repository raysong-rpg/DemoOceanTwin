// Fill out your copyright notice in the Description page of Project Settings.

#include "OceanGameMode.h"
#include "CustomPawn.h"
#include "OceanPlayerController.h"

AOceanGameMode::AOceanGameMode()
{
	// 设置默认Pawn类为CustomPawn（可以在蓝图中覆盖为BP_CustomPawn）
	DefaultPawnClass = ACustomPawn::StaticClass();

	// 设置默认PlayerController为OceanPlayerController
	PlayerControllerClass = AOceanPlayerController::StaticClass();

	// 如果想在C++中直接引用蓝图，可以使用以下代码（需要先创建蓝图）：
	// static ConstructorHelpers::FClassFinder<APawn> PawnBP(TEXT("/Game/BP_CustomPawn"));
	// if (PawnBP.Class != nullptr)
	// {
	//     DefaultPawnClass = PawnBP.Class;
	// }
}
