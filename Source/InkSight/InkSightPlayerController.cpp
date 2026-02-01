// Copyright Epic Games, Inc. All Rights Reserved.

#include "InkSightPlayerController.h"
#include "UIInterface.h"           // 确保你的接口头文件名字正确
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"

void AInkSightPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// 1. 添加基础输入映射 (保持你的原有逻辑)
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
	{
		Subsystem->AddMappingContext(InputMappingContext, 0);
	}

	// 2. 创建并显示常驻的子弹 UI
	if (IsLocalController() && AmmoWidgetClass)
	{
		AmmoWidgetInstance = CreateWidget<UUserWidget>(this, AmmoWidgetClass);
		if (AmmoWidgetInstance)
		{
			AmmoWidgetInstance->AddToViewport();
		}
	}

	// 3. 预创建菜单 UI (实例先存着，不加到视口)
	if (IsLocalController() && MenuWidgetClass)
	{
		MenuWidgetInstance = CreateWidget<UUserWidget>(this, MenuWidgetClass);
	}
}

void AInkSightPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// 绑定增强输入 Action
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (MenuAction)
		{
			// 绑定触发事件
			EnhancedInputComponent->BindAction(MenuAction, ETriggerEvent::Triggered, this, &AInkSightPlayerController::HandleMenuToggle);
		}
	}
}

void AInkSightPlayerController::HandleMenuToggle()
{
	if (!MenuWidgetInstance) return;

	if (MenuWidgetInstance->IsInViewport())
	{
		// 恢复游戏
		MenuWidgetInstance->RemoveFromParent();
		SetPause(false);
		bShowMouseCursor = false;
        
		// 切回纯游戏模式
		SetInputMode(FInputModeGameOnly());
	}
	else
	{
		// 开启菜单
		MenuWidgetInstance->AddToViewport();

		if (MenuWidgetInstance->GetClass()->ImplementsInterface(UUIInterface::StaticClass()))
		{
			IUIInterface::Execute_SetupUI(MenuWidgetInstance, TEXT("PAUSED"));
		}

		SetPause(true);
		bShowMouseCursor = true;
        
		// --- 关键修改：改用 GameAndUI ---
		FInputModeGameAndUI InputMode;
		InputMode.SetWidgetToFocus(MenuWidgetInstance->TakeWidget());
		// 确保即使在暂停/UI 模式下，也不要锁定鼠标，并允许输入传给 PlayerController
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
        
		SetInputMode(InputMode);
	}
}