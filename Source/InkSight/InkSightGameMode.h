#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "InkSightGameMode.generated.h"

UCLASS()
class INKSIGHT_API AInkSightGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AInkSightGameMode();

protected:
	virtual void BeginPlay() override;


	UPROPERTY(BlueprintReadOnly, Category = "Game Logic")
	int32 RemainingTime;
	
	/** 定时器句柄 */
	FTimerHandle GameTimerHandle;

	/** 每秒执行一次的函数 */
	void UpdateTimer();

	/** 失败时的逻辑 */
	void OnGameFailed();
};