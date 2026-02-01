#include "ExitZone.h"
#include "Components/BoxComponent.h"
#include "UIInterface.h"
#include "Blueprint/UserWidget.h"
#include "InkSight/InkSightPlayerController.h"

AExitZone::AExitZone()
{
	PrimaryActorTick.bCanEverTick = false;

	// 使用方块碰撞作为终点区域
	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent = TriggerBox;
	TriggerBox->SetBoxExtent(FVector(100.f, 100.f, 100.f)); // 默认大小

	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AExitZone::OnOverlapBegin);
}

void AExitZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	// 检查进入的是不是玩家
	AInkSightPlayerController* PC = Cast<AInkSightPlayerController>(GetWorld()->GetFirstPlayerController());
    
	// 如果 OtherActor 是当前玩家控制的角色
	if (PC && OtherActor == PC->GetPawn())
	{
		if (PC->MenuWidgetInstance)
		{
			// 1. 弹出菜单
			if (!PC->MenuWidgetInstance->IsInViewport())
			{
				PC->MenuWidgetInstance->AddToViewport();
			}

			// 2. 调用接口显示“胜利” (传递 SUCCESS 字符串)
			if (PC->MenuWidgetInstance->GetClass()->ImplementsInterface(UUIInterface::StaticClass()))
			{
				IUIInterface::Execute_SetupUI(PC->MenuWidgetInstance, TEXT("MISSION SUCCESS"));
			}

			// 3. 暂停并显示鼠标
			PC->SetPause(true);
			PC->bShowMouseCursor = true;
			PC->SetInputMode(FInputModeUIOnly());
		}
	}
}