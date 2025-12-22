#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MazeRunnerGameMode.generated.h"

UCLASS()
class MAZERUNNER_API AMazeRunnerGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMazeRunnerGameMode();

	// Current score
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 CurrentScore;

	// Current level
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	int32 CurrentLevel;

	// Level start time
	UPROPERTY(BlueprintReadOnly, Category = "Game")
	float LevelStartTime;

	// Number of enemies per level
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 BaseEnemiesPerLevel = 5;

	// Enemy increase per level
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 EnemiesIncreasePerLevel = 2;

	// Score for completing level
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 LevelCompletionScore = 500;

	// Time bonus multiplier (points per second saved)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	float TimeBonusMultiplier = 10.0f;

	// Target time for max bonus (seconds)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	float TargetLevelTime = 120.0f;

	// Maze generator reference
	UPROPERTY(BlueprintReadWrite, Category = "Game")
	class AMazeGenerator* MazeGenerator;

	// Level exit trigger reference
	UPROPERTY(BlueprintReadWrite, Category = "Game")
	class ALevelExitTrigger* LevelExitTrigger;

	// Add score
	UFUNCTION(BlueprintCallable, Category = "Game")
	void AddScore(int32 Points);

	// Start new level
	UFUNCTION(BlueprintCallable, Category = "Game")
	void StartNewLevel();

	// Complete level
	UFUNCTION(BlueprintCallable, Category = "Game")
	void CompleteLevel();

	// Spawn enemies for current level
	UFUNCTION(BlueprintCallable, Category = "Game")
	void SpawnEnemies();

	// Get current level time
	UFUNCTION(BlueprintCallable, Category = "Game")
	float GetCurrentLevelTime() const;

	// Check if player is outside maze bounds
	UFUNCTION(BlueprintCallable, Category = "Game")
	bool IsPlayerOutsideMaze() const;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	void InitializeLevel();
	int32 CalculateTimeBonus(float CompletionTime) const;
};
