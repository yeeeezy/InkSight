#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MazeGenerator.generated.h"

enum class EMazeCell { Wall, Path };

UCLASS()
class INKSIGHT_API AMazeGenerator : public AActor
{
    GENERATED_BODY()
	
public:	
    AMazeGenerator();

protected:
    virtual void BeginPlay() override;

    UPROPERTY(EditAnywhere, Category = "Maze Config")
    int32 Width = 15;

    UPROPERTY(EditAnywhere, Category = "Maze Config")
    int32 Height = 15;

    UPROPERTY(EditAnywhere, Category = "Maze Config")
    int32 Seed = 12345;

    UPROPERTY(EditAnywhere, Category = "Maze Config")
    float TileSize = 400.0f;

    // --- 【新增】透明材质变量 (在蓝图中设置) ---
    UPROPERTY(EditAnywhere, Category = "Maze Config")
    UMaterialInterface* InvisibleMaterial;

private:
    TArray<EMazeCell> MazeData;
    FRandomStream RandomStream;
    UStaticMesh* DefaultMesh; // 注意：你cpp里用了DefaultMesh，头文件里记得声明它

    void GenerateMaze();
    void CarvePath(int32 X, int32 Y);
    void SpawnMaze();
	
    int32 GetIndex(int32 X, int32 Y) const { return X + Y * Width; }
};