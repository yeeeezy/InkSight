#include "AmmoPickup.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "InkSight/TP_WeaponComponent.h"
#include "Kismet/KismetMathLibrary.h"

AAmmoPickup::AAmmoPickup()
{
    // 开启 Tick 以便 UI 旋转
    PrimaryActorTick.bCanEverTick = true;

    // 1. 模型
    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    // 2. 碰撞球
    SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
    SphereComponent->SetupAttachment(RootComponent);
    SphereComponent->SetSphereRadius(120.f); 

    // 3. UI 组件
    FloatingTextWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("FloatingTextWidget"));
    FloatingTextWidget->SetupAttachment(RootComponent);
    FloatingTextWidget->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f)); 
    
    // 关键点：设置为 World 空间，并保持可见
    FloatingTextWidget->SetWidgetSpace(EWidgetSpace::World);
    FloatingTextWidget->SetDrawSize(FVector2D(300.f, 150.0f));
    FloatingTextWidget->SetVisibility(true); // 始终显示

    // 4. 绑定拾取事件
    SphereComponent->OnComponentBeginOverlap.AddDynamic(this, &AAmmoPickup::OnOverlapBegin);
}

void AAmmoPickup::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // 面向玩家逻辑：无论玩家在那，UI 都正对着屏幕
    if (FloatingTextWidget)
    {
        APlayerCameraManager* CamManager = GetWorld()->GetFirstPlayerController()->PlayerCameraManager;
        if (CamManager)
        {
            FRotator LookAtRot = UKismetMathLibrary::FindLookAtRotation(FloatingTextWidget->GetComponentLocation(), CamManager->GetCameraLocation());
            FloatingTextWidget->SetWorldRotation(LookAtRot);
        }
    }
}

void AAmmoPickup::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
    if (OtherActor && OtherActor != this)
    {
       UTP_WeaponComponent* WeaponComp = Cast<UTP_WeaponComponent>(OtherActor->GetComponentByClass(UTP_WeaponComponent::StaticClass()));

       if (WeaponComp)
       {
          // 满弹检测逻辑
          if (WeaponComp->CurrentAmmo >= WeaponComp->MaxAmmo)
          {
             return; 
          }

          // 限制最大值并增加
          WeaponComp->CurrentAmmo = FMath::Clamp(WeaponComp->CurrentAmmo + AmmoBonus, 0, WeaponComp->MaxAmmo); 

          if (GEngine)
          {
             GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Yellow, FString::Printf(TEXT("Ammo Picked Up! Current: %d/%d"), WeaponComp->CurrentAmmo, WeaponComp->MaxAmmo));
          }
          
          Destroy();
       }
    }
}