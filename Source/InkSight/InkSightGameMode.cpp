#include "InkSightGameMode.h"
#include "InkSightPlayerController.h"
#include "UIInterface.h"
#include "TimerManager.h"
#include "Blueprint/UserWidget.h"

AInkSightGameMode::AInkSightGameMode()
{
	// 设置初始时间为 120 秒 (2分钟)
	RemainingTime = 120;
}

void AInkSightGameMode::BeginPlay()
{
	Super::BeginPlay();

	// 启动定时器：每 1 秒执行一次 UpdateTimer，循环执行
	GetWorldTimerManager().SetTimer(GameTimerHandle, this, &AInkSightGameMode::UpdateTimer, 1.0f, true);
}

void AInkSightGameMode::UpdateTimer()
{
	if (RemainingTime > 0)
	{
		RemainingTime--;
        
		// 可选：在屏幕上打印当前剩余时间用于调试
		// GEngine->AddOnScreenDebugMessage(1, 1.0f, FColor::Red, FString::Printf(TEXT("Time Left: %d"), RemainingTime));
	}
	else
	{
		// 时间到，停止计时器并触发失败
		GetWorldTimerManager().ClearTimer(GameTimerHandle);
		OnGameFailed();
	}
}

void AInkSightGameMode::OnGameFailed()
{
	// 1. 获取 PlayerController
	AInkSightPlayerController* PC = Cast<AInkSightPlayerController>(GetWorld()->GetFirstPlayerController());
    
	if (PC && PC->MenuWidgetInstance)
	{
		// 2. 就像你之前做的一样，把菜单 UI 弹出来
		if (!PC->MenuWidgetInstance->IsInViewport())
		{
			PC->MenuWidgetInstance->AddToViewport();
		}

		// 3. 调用 SetupUI 接口，传入 "FAILED" 或 "TIME OUT"
		if (PC->MenuWidgetInstance->GetClass()->ImplementsInterface(UUIInterface::StaticClass()))
		{
			IUIInterface::Execute_SetupUI(PC->MenuWidgetInstance, TEXT("GAME FAILED"));
		}

		// 4. 设置游戏状态：弹出鼠标并暂停
		PC->SetPause(true);
		PC->bShowMouseCursor = true;
        
		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(PC->MenuWidgetInstance->TakeWidget());
		PC->SetInputMode(InputMode);
	}
}