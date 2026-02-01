#include "MazeGenerator.h"
#include "Engine/StaticMeshActor.h"       // 必须包含
#include "Components/StaticMeshComponent.h" // 必须包含

AMazeGenerator::AMazeGenerator()
{
    PrimaryActorTick.bCanEverTick = false;

    // 获取引擎内置的 Cube 模型
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("/Engine/BasicShapes/Cube"));
    if (MeshAsset.Succeeded())
    {
        DefaultMesh = MeshAsset.Object;
    }
}

void AMazeGenerator::BeginPlay()
{
    Super::BeginPlay();
    
    // 1. 初始化随机流
    RandomStream = FRandomStream(Seed);

    // 2. 初始化全为墙
    MazeData.Init(EMazeCell::Wall, Width * Height);

    // 3. 生成逻辑
    GenerateMaze();

    // 4. 放置物体
    SpawnMaze();
}

void AMazeGenerator::GenerateMaze()
{
    // 从 (1, 1) 开始递归打洞
    CarvePath(1, 1);

    // 设置入口和出口
    MazeData[GetIndex(1, 0)] = EMazeCell::Path; 
    MazeData[GetIndex(Width - 2, Height - 1)] = EMazeCell::Path; 
}

void AMazeGenerator::CarvePath(int32 X, int32 Y)
{
    MazeData[GetIndex(X, Y)] = EMazeCell::Path;

    // 定义四个方向并随机打乱
    TArray<FIntPoint> Directions = { {0, 2}, {0, -2}, {2, 0}, {-2, 0} };
    for (int32 i = Directions.Num() - 1; i > 0; i--)
    {
        int32 j = RandomStream.RandRange(0, i);
        Directions.Swap(i, j);
    }

    for (const FIntPoint& Dir : Directions)
    {
        int32 NX = X + Dir.X;
        int32 NY = Y + Dir.Y;

        if (NX > 0 && NX < Width - 1 && NY > 0 && NY < Height - 1)
        {
            if (MazeData[GetIndex(NX, NY)] == EMazeCell::Wall)
            {
                MazeData[GetIndex(X + Dir.X / 2, Y + Dir.Y / 2)] = EMazeCell::Path;
                CarvePath(NX, NY);
            }
        }
    }
}

void AMazeGenerator::SpawnMaze()
{
    UWorld* World = GetWorld();
    if (!World || !DefaultMesh) return;

    for (int32 Y = 0; Y < Height; Y++)
    {
        for (int32 X = 0; X < Width; X++)
        {
            if (MazeData[GetIndex(X, Y)] == EMazeCell::Wall)
            {
                FVector Location = GetActorLocation() + FVector(X * TileSize, Y * TileSize, TileSize / 2.0f);
                
                // 生成一个简单的 StaticMeshActor
                AStaticMeshActor* NewWall = World->SpawnActor<AStaticMeshActor>(AStaticMeshActor::StaticClass(), Location, FRotator::ZeroRotator);
                
                if (NewWall)
                {
                    UStaticMeshComponent* MeshComp = NewWall->GetStaticMeshComponent();
                    
                    // --- 必须加上这一行，否则会因为移动性报错 (抽搐问题) ---
                    MeshComp->SetMobility(EComponentMobility::Movable);

                    MeshComp->SetStaticMesh(DefaultMesh);
                    
                    float Scale = TileSize / 100.0f;
                    NewWall->SetActorScale3D(FVector(Scale, Scale, Scale));

                    // --- 【新增】这里应用你在蓝图中设置的透明材质 ---
                    if (InvisibleMaterial)
                    {
                        MeshComp->SetMaterial(0, InvisibleMaterial);
                    }

                    MeshComp->SetCastShadow(false); 
                }
            }
        }
    }
}