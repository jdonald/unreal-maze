#include "MazeGenerator.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AMazeGenerator::AMazeGenerator()
{
	PrimaryActorTick.bCanEverTick = false;

	// Create root component
	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	// Load default cube mesh
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMeshAsset(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMeshAsset.Succeeded())
	{
		HedgeMesh = CubeMeshAsset.Object;
		FloorMesh = CubeMeshAsset.Object;
	}
}

void AMazeGenerator::BeginPlay()
{
	Super::BeginPlay();
}

void AMazeGenerator::GenerateMaze()
{
	ClearMaze();
	GenerateMazeData();
	CreateMazeFloor();
	CreateMazeWalls();
}

void AMazeGenerator::ClearMaze()
{
	// Remove all existing walls
	for (UStaticMeshComponent* Wall : WallComponents)
	{
		if (Wall)
		{
			Wall->DestroyComponent();
		}
	}
	WallComponents.Empty();

	// Remove all existing floors
	for (UStaticMeshComponent* Floor : FloorComponents)
	{
		if (Floor)
		{
			Floor->DestroyComponent();
		}
	}
	FloorComponents.Empty();

	MazeGrid.Empty();
}

void AMazeGenerator::GenerateMazeData()
{
	// Initialize grid with walls
	MazeGrid.SetNum(MazeHeight);
	for (int32 i = 0; i < MazeHeight; i++)
	{
		MazeGrid[i].Init(true, MazeWidth);
	}

	// Visited array for maze generation
	TArray<TArray<bool>> Visited;
	Visited.SetNum(MazeHeight);
	for (int32 i = 0; i < MazeHeight; i++)
	{
		Visited[i].Init(false, MazeWidth);
	}

	// Start from random odd position
	int32 StartX = (FMath::RandRange(0, (MazeWidth - 1) / 2)) * 2 + 1;
	int32 StartY = (FMath::RandRange(0, (MazeHeight - 1) / 2)) * 2 + 1;

	StartPos = FIntPoint(StartX, StartY);

	// Generate maze using recursive backtracking
	CarvePassagesFrom(StartX, StartY, Visited);

	// Set end position at opposite corner
	EndPos = FIntPoint(MazeWidth - 2, MazeHeight - 2);
	if (MazeGrid.IsValidIndex(EndPos.Y) && MazeGrid[EndPos.Y].IsValidIndex(EndPos.X))
	{
		MazeGrid[EndPos.Y][EndPos.X] = false;
	}
}

void AMazeGenerator::CarvePassagesFrom(int32 X, int32 Y, TArray<TArray<bool>>& Visited)
{
	// Mark current cell as path and visited
	if (MazeGrid.IsValidIndex(Y) && MazeGrid[Y].IsValidIndex(X))
	{
		MazeGrid[Y][X] = false;
		Visited[Y][X] = true;
	}

	// Direction vectors (N, S, E, W)
	TArray<FIntPoint> Directions = {
		FIntPoint(0, -2),  // North
		FIntPoint(0, 2),   // South
		FIntPoint(2, 0),   // East
		FIntPoint(-2, 0)   // West
	};

	// Shuffle directions for randomness
	for (int32 i = Directions.Num() - 1; i > 0; i--)
	{
		int32 j = FMath::RandRange(0, i);
		Directions.Swap(i, j);
	}

	// Try each direction
	for (const FIntPoint& Dir : Directions)
	{
		int32 NewX = X + Dir.X;
		int32 NewY = Y + Dir.Y;

		// Check if new position is valid and unvisited
		if (IsValidPosition(NewX, NewY) && !Visited[NewY][NewX])
		{
			// Carve path between current and new cell
			int32 WallX = X + Dir.X / 2;
			int32 WallY = Y + Dir.Y / 2;

			if (MazeGrid.IsValidIndex(WallY) && MazeGrid[WallY].IsValidIndex(WallX))
			{
				MazeGrid[WallY][WallX] = false;
			}

			// Recursively carve from new position
			CarvePassagesFrom(NewX, NewY, Visited);
		}
	}
}

void AMazeGenerator::CreateMazeFloor()
{
	UStaticMesh* MeshToUse = FloorMesh ? FloorMesh : HedgeMesh;

	if (!MeshToUse)
	{
		UE_LOG(LogTemp, Warning, TEXT("No mesh available for floor generation!"));
		return;
	}

	// Create floor tiles for the entire grid area
	for (int32 Y = 0; Y < MazeHeight; Y++)
	{
		for (int32 X = 0; X < MazeWidth; X++)
		{
			// Create floor component
			FString ComponentName = FString::Printf(TEXT("Floor_%d_%d"), X, Y);
			UStaticMeshComponent* FloorComponent = NewObject<UStaticMeshComponent>(this, FName(*ComponentName));

			if (FloorComponent)
			{
				FloorComponent->SetupAttachment(RootComponent);
				FloorComponent->SetStaticMesh(MeshToUse);

				if (FloorMaterial)
				{
					FloorComponent->SetMaterial(0, FloorMaterial);
				}
				else if (HedgeMaterial && !FloorMesh)
				{
					// Use hedge material if using hedge mesh as fallback
					FloorComponent->SetMaterial(0, HedgeMaterial);
				}

				// Position the floor below Z=0
				FVector Location(
					X * CellSize,
					Y * CellSize,
					-FloorThickness / 2.0f
				);
				FloorComponent->SetWorldLocation(GetActorLocation() + Location);

				// Scale to match cell size
				FVector Scale(
					CellSize / 100.0f,
					CellSize / 100.0f,
					FloorThickness / 100.0f
				);
				FloorComponent->SetWorldScale3D(Scale);

				// Enable collision
				FloorComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
				FloorComponent->SetCollisionResponseToAllChannels(ECR_Block);

				FloorComponent->RegisterComponent();
				FloorComponents.Add(FloorComponent);
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Maze floor generated with %d tiles"), FloorComponents.Num());
}

void AMazeGenerator::CreateMazeWalls()
{
	if (!HedgeMesh)
	{
		UE_LOG(LogTemp, Warning, TEXT("HedgeMesh not set in MazeGenerator!"));
		return;
	}

	// Create walls based on maze grid
	for (int32 Y = 0; Y < MazeHeight; Y++)
	{
		for (int32 X = 0; X < MazeWidth; X++)
		{
			if (MazeGrid[Y][X])  // This is a wall
			{
				// Create wall component
				FString ComponentName = FString::Printf(TEXT("Wall_%d_%d"), X, Y);
				UStaticMeshComponent* WallComponent = NewObject<UStaticMeshComponent>(this, FName(*ComponentName));

				if (WallComponent)
				{
					WallComponent->SetupAttachment(RootComponent);
					WallComponent->SetStaticMesh(HedgeMesh);

					if (HedgeMaterial)
					{
						WallComponent->SetMaterial(0, HedgeMaterial);
					}

					// Position the wall
					FVector Location(
						X * CellSize,
						Y * CellSize,
						WallHeight / 2.0f
					);
					WallComponent->SetWorldLocation(GetActorLocation() + Location);

					// Scale to match cell size
					FVector Scale(
						CellSize / 100.0f,
						CellSize / 100.0f,
						WallHeight / 100.0f
					);
					WallComponent->SetWorldScale3D(Scale);

					// Enable collision
					WallComponent->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
					WallComponent->SetCollisionResponseToAllChannels(ECR_Block);

					WallComponent->RegisterComponent();
					WallComponents.Add(WallComponent);
				}
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Maze generated with %d walls"), WallComponents.Num());
}

bool AMazeGenerator::IsValidPosition(int32 X, int32 Y) const
{
	return X > 0 && X < MazeWidth - 1 && Y > 0 && Y < MazeHeight - 1;
}

FVector AMazeGenerator::GetRandomSpawnPoint() const
{
	if (MazeGrid.Num() == 0)
	{
		return FVector::ZeroVector;
	}

	// Find random open space
	TArray<FIntPoint> OpenSpaces;
	for (int32 Y = 1; Y < MazeHeight - 1; Y++)
	{
		for (int32 X = 1; X < MazeWidth - 1; X++)
		{
			if (!MazeGrid[Y][X])  // Path
			{
				OpenSpaces.Add(FIntPoint(X, Y));
			}
		}
	}

	if (OpenSpaces.Num() > 0)
	{
		FIntPoint RandomPoint = OpenSpaces[FMath::RandRange(0, OpenSpaces.Num() - 1)];
		return GetActorLocation() + FVector(
			RandomPoint.X * CellSize,
			RandomPoint.Y * CellSize,
			100.0f  // Slight elevation above ground
		);
	}

	return GetActorLocation() + FVector(CellSize, CellSize, 100.0f);
}

FVector AMazeGenerator::GetExitLocation() const
{
	return GetActorLocation() + FVector(
		EndPos.X * CellSize,
		EndPos.Y * CellSize,
		100.0f
	);
}
