#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MazeGenerator.generated.h"

UCLASS()
class MAZERUNNER_API AMazeGenerator : public AActor
{
	GENERATED_BODY()

public:
	AMazeGenerator();

	// Maze dimensions
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	int32 MazeWidth = 21;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	int32 MazeHeight = 21;

	// Cell size in Unreal units
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	float CellSize = 400.0f;

	// Wall height
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	float WallHeight = 300.0f;

	// Wall thickness
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	float WallThickness = 50.0f;

	// Hedge wall mesh (assign in Blueprint)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	UStaticMesh* HedgeMesh;

	// Hedge material (assign in Blueprint)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	UMaterialInterface* HedgeMaterial;

	// Floor mesh (optional, defaults to HedgeMesh if not set)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	UStaticMesh* FloorMesh;

	// Floor material (optional)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	UMaterialInterface* FloorMaterial;

	// Floor thickness
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Maze")
	float FloorThickness = 50.0f;

	// Generate the maze
	UFUNCTION(BlueprintCallable, Category = "Maze")
	void GenerateMaze();

	// Clear existing maze
	UFUNCTION(BlueprintCallable, Category = "Maze")
	void ClearMaze();

	// Get random spawn point
	UFUNCTION(BlueprintCallable, Category = "Maze")
	FVector GetRandomSpawnPoint() const;

	// Get exit location
	UFUNCTION(BlueprintCallable, Category = "Maze")
	FVector GetExitLocation() const;

protected:
	virtual void BeginPlay() override;

private:
	// Maze grid (true = wall, false = path)
	TArray<TArray<bool>> MazeGrid;

	// Generated wall actors
	UPROPERTY()
	TArray<UStaticMeshComponent*> WallComponents;

	// Generated floor actors
	UPROPERTY()
	TArray<UStaticMeshComponent*> FloorComponents;

	// Generate maze using recursive backtracking
	void GenerateMazeData();
	void CarvePassagesFrom(int32 X, int32 Y, TArray<TArray<bool>>& Visited);

	// Create visual representation
	void CreateMazeWalls();
	void CreateMazeFloor();

	// Helper to check if position is valid
	bool IsValidPosition(int32 X, int32 Y) const;

	// Start and end positions
	FIntPoint StartPos;
	FIntPoint EndPos;
};
