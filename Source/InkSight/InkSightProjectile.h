#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InkSightProjectile.generated.h"

// 前向声明，减少编译负担
class USphereComponent;
class UProjectileMovementComponent;
class UNiagaraSystem;
class UMaterialInterface;

UCLASS(config=Game)
class AInkSightProjectile : public AActor
{
	GENERATED_BODY()

public:
	AInkSightProjectile();

	/** 碰撞组件 */
	UPROPERTY(VisibleDefaultsOnly, Category=Projectile)
	USphereComponent* CollisionComp;

	/** 移动组件 */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Movement, meta = (AllowPrivateAccess = "true"))
	UProjectileMovementComponent* ProjectileMovement;

	/** 碰撞后生成的粒子特效 (Niagara) */
	UPROPERTY(EditAnywhere, Category = "Effects")
	UNiagaraSystem* HitEffect;

	/** 碰撞后生成的贴纸材质 (Decal) */
	UPROPERTY(EditAnywhere, Category = "Effects")
	UMaterialInterface* PaintDecalMaterial;

	/** 碰撞回调 */
	UFUNCTION()
	void OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};