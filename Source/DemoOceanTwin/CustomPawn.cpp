// Fill out your copyright notice in the Description page of Project Settings.

#include "CustomPawn.h"
#include "GameFramework/FloatingPawnMovement.h"
#include "Components/InputComponent.h"

ACustomPawn::ACustomPawn()
{
	// 设置默认基础移动速度 (cm/s)
	BaseMovementSpeed = 2000.0f;

	// 设置默认加速倍数
	SpeedBoostMultiplier = 5.0f;

	// 初始化加速状态
	bIsBoosting = false;
}

void ACustomPawn::BeginPlay()
{
	Super::BeginPlay();

	// 在游戏开始时，将基础速度应用到MovementComponent
	if (UFloatingPawnMovement* FloatingMovement = Cast<UFloatingPawnMovement>(GetMovementComponent()))
	{
		FloatingMovement->MaxSpeed = BaseMovementSpeed;

		// 设置超高的加速度和减速度，实现即时响应（无惯性）
		// 这样可以让速度几乎瞬间达到MaxSpeed，松开按键立刻停止
		FloatingMovement->Acceleration = 100000.0f;
		FloatingMovement->Deceleration = 100000.0f;

		UE_LOG(LogTemp, Log, TEXT("CustomPawn: Base Movement Speed set to %.0f cm/s (Instant Response Mode)"), BaseMovementSpeed);
	}
}

void ACustomPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// 先调用父类的输入设置（保留DefaultPawn的所有输入）
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// 绑定Shift键的按下和释放事件
	PlayerInputComponent->BindAction("SpeedBoost", IE_Pressed, this, &ACustomPawn::StartSpeedBoost);
	PlayerInputComponent->BindAction("SpeedBoost", IE_Released, this, &ACustomPawn::StopSpeedBoost);
}

void ACustomPawn::StartSpeedBoost()
{
	if (bIsBoosting)
		return;

	bIsBoosting = true;

	// 获取MovementComponent并修改速度
	if (UFloatingPawnMovement* FloatingMovement = Cast<UFloatingPawnMovement>(GetMovementComponent()))
	{
		// 只修改最大速度，保持超高的加速度和减速度不变（即时响应）
		FloatingMovement->MaxSpeed = BaseMovementSpeed * SpeedBoostMultiplier;

		UE_LOG(LogTemp, Log, TEXT("Speed Boost ON: MaxSpeed %.0f -> %.0f"),
			BaseMovementSpeed, FloatingMovement->MaxSpeed);
	}
}

void ACustomPawn::StopSpeedBoost()
{
	if (!bIsBoosting)
		return;

	bIsBoosting = false;

	// 恢复原始速度，保持超高的加速度和减速度不变（即时响应）
	if (UFloatingPawnMovement* FloatingMovement = Cast<UFloatingPawnMovement>(GetMovementComponent()))
	{
		FloatingMovement->MaxSpeed = BaseMovementSpeed;

		UE_LOG(LogTemp, Log, TEXT("Speed Boost OFF: MaxSpeed %.0f"), FloatingMovement->MaxSpeed);
	}
}
