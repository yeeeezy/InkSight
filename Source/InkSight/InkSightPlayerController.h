// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "InkSightPlayerController.generated.h"

// 前向声明，减少头文件包含，加快编译
class UInputMappingContext;
class UInputAction;
class UUserWidget;

UCLASS()
class INKSIGHT_API AInkSightPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	/** 1. 子弹显示 UI 类 (WBP_AmmoCount) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> AmmoWidgetClass;

	/** 2. 状态菜单 UI 类 (WBP_GameStateUI) */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> MenuWidgetClass;

	/** 3. 增强输入 Action (在这里指定你的 IA_Menu) */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputAction* MenuAction;

	/** 存储 UI 实例 */
	UPROPERTY(BlueprintReadOnly, Category = "UI")
	UUserWidget* AmmoWidgetInstance;

	UPROPERTY(BlueprintReadOnly, Category = "UI")
	UUserWidget* MenuWidgetInstance;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	/** Tab 键触发的逻辑函数 */
	void HandleMenuToggle();

	/** 基础输入映射上下文 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	UInputMappingContext* InputMappingContext;
};