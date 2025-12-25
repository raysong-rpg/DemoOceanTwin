// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/DefaultPawn.h"
#include "CustomPawn.generated.h"

/**
 * CustomPawn - 直接继承自ADefaultPawn，完全复用引擎的实现
 * 添加了Shift加速功能
 */
UCLASS()
class DEMOOCEANTWIN_API ACustomPawn : public ADefaultPawn
{
	GENERATED_BODY()

public:
	ACustomPawn();

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** 基础移动速度 (cm/s) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement|Speed", meta = (ClampMin = "100.0", ClampMax = "10000.0"))
	float BaseMovementSpeed;

	/** 加速倍数（按下Shift时的速度倍率） */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement|Speed", meta = (ClampMin = "1.0", ClampMax = "20.0"))
	float SpeedBoostMultiplier;

protected:
	virtual void BeginPlay() override;

	/** 开始加速 */
	void StartSpeedBoost();

	/** 停止加速 */
	void StopSpeedBoost();

private:
	/** 当前是否处于加速状态 */
	bool bIsBoosting;
};
