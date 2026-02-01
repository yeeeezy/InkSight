#include "InkSightProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Components/SphereComponent.h"
#include "Components/DecalComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraFunctionLibrary.h" // 必须包含这个
#include "NiagaraComponent.h"

AInkSightProjectile::AInkSightProjectile() 
{
    // 碰撞设置
    CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
    CollisionComp->InitSphereRadius(5.0f);
    CollisionComp->BodyInstance.SetCollisionProfileName("Projectile");
    CollisionComp->OnComponentHit.AddDynamic(this, &AInkSightProjectile::OnHit);
    
    RootComponent = CollisionComp;

    // 移动设置
    ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
    ProjectileMovement->UpdatedComponent = CollisionComp;
    ProjectileMovement->InitialSpeed = 5000.f;
    ProjectileMovement->MaxSpeed = 5000.f;
    ProjectileMovement->bRotationFollowsVelocity = true;
    
    // 开启反弹逻辑，这样子弹在碰撞后不会立即消失
    ProjectileMovement->bShouldBounce = true; 
    ProjectileMovement->Bounciness = 0.5f;     // 弹力系数
    ProjectileMovement->Friction = 0.2f;       // 摩擦力

    // 默认寿命
    InitialLifeSpan = 5.0f;
}

void AInkSightProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
    if ((OtherActor != nullptr) && (OtherActor != this))
    {
        // 1. 物理反馈：给被打到的物体一个冲量
        if (OtherComp != nullptr && OtherComp->IsSimulatingPhysics())
        {
            OtherComp->AddImpulseAtLocation(GetVelocity() * 100.0f, GetActorLocation());
        }

        // 2. 生成 Niagara 粒子特效 (解决透明墙显示问题)
        if (HitEffect)
        {
            // 使用 SpawnSystemAtLocation 而不是 SpawnEmitterAtLocation
            UNiagaraFunctionLibrary::SpawnSystemAtLocation(
                GetWorld(),
                HitEffect,
                Hit.ImpactPoint,
                Hit.ImpactNormal.Rotation()
            );
        }

        // 3. 生成持久 Decal (环境痕迹)
        if (PaintDecalMaterial)
        {
            // 投影方向对着法线
            FRotator DecalRotation = Hit.ImpactNormal.Rotation();

            UGameplayStatics::SpawnDecalAtLocation(
                GetWorld(),
                PaintDecalMaterial,
                FVector(128.0f, 64.0f, 64.0f), // X轴厚度设为128，解决墙角折叠问题
                Hit.ImpactPoint,
                DecalRotation,
                30.0f // 30秒后自动消失，保护性能
            );
        }

        // --- 注意：由于你不想销毁子弹，这里不调用 Destroy() ---
        // 为了防止子弹在同一处短时间触发大量贴纸，可以设置一个小冷却
        // 或者在撞击后降低其速度
        // ProjectileMovement->Velocity *= 0.5f; 
    }
}