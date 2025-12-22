#include "MazeRunnerGameMode.h"
#include "MazePlayerCharacter.h"
#include "MazeGenerator.h"
#include "EnemyCharacter.h"
#include "LevelExitTrigger.h"
#include "MazeRunnerHUD.h"
#include "Kismet/GameplayStatics.h"
#include "EngineUtils.h"
#include "UObject/ConstructorHelpers.h"

AMazeRunnerGameMode::AMazeRunnerGameMode()
{
	// Set default pawn class to BP_Player blueprint (which has Input Actions configured)
	static ConstructorHelpers::FClassFinder<APawn> PlayerBPClass(TEXT("/Game/Blueprints/BP_Player"));
	if (PlayerBPClass.Succeeded())
	{
		DefaultPawnClass = PlayerBPClass.Class;
	}
	else
	{
		// Fallback to C++ class if blueprint not found
		DefaultPawnClass = AMazePlayerCharacter::StaticClass();
	}

	// Set HUD class
	HUDClass = AMazeRunnerHUD::StaticClass();

	// Initialize game state
	CurrentScore = 0;
	CurrentLevel = 1;
	LevelStartTime = 0.0f;

	PrimaryActorTick.bCanEverTick = true;
}

void AMazeRunnerGameMode::BeginPlay()
{
	Super::BeginPlay();

	// Find or spawn maze generator
	for (TActorIterator<AMazeGenerator> It(GetWorld()); It; ++It)
	{
		MazeGenerator = *It;
		break;
	}

	if (!MazeGenerator)
	{
		// Spawn maze generator if not found
		FActorSpawnParameters SpawnParams;
		MazeGenerator = GetWorld()->SpawnActor<AMazeGenerator>(AMazeGenerator::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, SpawnParams);
	}

	// Initialize first level
	InitializeLevel();
}

void AMazeRunnerGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Check if player escaped the maze
	if (IsPlayerOutsideMaze())
	{
		UE_LOG(LogTemp, Log, TEXT("Player escaped the maze!"));
		CompleteLevel();
	}
}

void AMazeRunnerGameMode::InitializeLevel()
{
	LevelStartTime = GetWorld()->GetTimeSeconds();

	// Generate maze
	if (MazeGenerator)
	{
		MazeGenerator->GenerateMaze();

		// Spawn player at start
		APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
		if (PlayerPawn)
		{
			FVector SpawnLocation = MazeGenerator->GetRandomSpawnPoint();
			
			// Update player spawn location for respawn
			AMazePlayerCharacter* Player = Cast<AMazePlayerCharacter>(PlayerPawn);
			if (Player)
			{
				// Update spawn point and reset player
				Player->SetSpawnLocation(SpawnLocation, Player->GetActorRotation());
				Player->Respawn();
			}
			else
			{
				// Fallback if casting fails
				PlayerPawn->SetActorLocation(SpawnLocation);
			}
		}

		// Spawn level exit trigger
		FVector ExitLocation = MazeGenerator->GetExitLocation();
		FActorSpawnParameters ExitSpawnParams;

		// Destroy old exit trigger if it exists
		if (LevelExitTrigger)
		{
			LevelExitTrigger->Destroy();
		}

		LevelExitTrigger = GetWorld()->SpawnActor<ALevelExitTrigger>(
			ALevelExitTrigger::StaticClass(),
			ExitLocation,
			FRotator::ZeroRotator,
			ExitSpawnParams
		);

		if (LevelExitTrigger)
		{
			UE_LOG(LogTemp, Log, TEXT("Spawned level exit at %s"), *ExitLocation.ToString());
		}

		// Spawn enemies
		SpawnEnemies();
	}

	UE_LOG(LogTemp, Log, TEXT("Level %d started!"), CurrentLevel);
}

void AMazeRunnerGameMode::AddScore(int32 Points)
{
	CurrentScore += Points;
	UE_LOG(LogTemp, Log, TEXT("Score: %d (+%d)"), CurrentScore, Points);
}

void AMazeRunnerGameMode::StartNewLevel()
{
	CurrentLevel++;
	InitializeLevel();
}

void AMazeRunnerGameMode::CompleteLevel()
{
	float CompletionTime = GetCurrentLevelTime();

	// Award level completion score
	AddScore(LevelCompletionScore);

	// Award time bonus
	int32 TimeBonus = CalculateTimeBonus(CompletionTime);
	if (TimeBonus > 0)
	{
		AddScore(TimeBonus);
		UE_LOG(LogTemp, Log, TEXT("Time Bonus: %d points!"), TimeBonus);
	}

	UE_LOG(LogTemp, Warning, TEXT("=== LEVEL %d COMPLETE! ==="), CurrentLevel);
	UE_LOG(LogTemp, Warning, TEXT("Completion Time: %.1f seconds"), CompletionTime);
	UE_LOG(LogTemp, Warning, TEXT("Level Score: %d points"), LevelCompletionScore);
	if (TimeBonus > 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Time Bonus: %d points"), TimeBonus);
	}
	UE_LOG(LogTemp, Warning, TEXT("Total Score: %d"), CurrentScore);
	UE_LOG(LogTemp, Warning, TEXT("Starting Level %d in 3 seconds..."), CurrentLevel + 1);

	// Start next level after delay
	FTimerHandle LevelTransitionTimer;
	GetWorld()->GetTimerManager().SetTimer(LevelTransitionTimer, this, &AMazeRunnerGameMode::StartNewLevel, 3.0f, false);
}

void AMazeRunnerGameMode::SpawnEnemies()
{
	if (!MazeGenerator)
	{
		return;
	}

	int32 NumEnemies = BaseEnemiesPerLevel + (CurrentLevel - 1) * EnemiesIncreasePerLevel;

	for (int32 i = 0; i < NumEnemies; i++)
	{
		FVector SpawnLocation = MazeGenerator->GetRandomSpawnPoint();
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AEnemyCharacter* Enemy = GetWorld()->SpawnActor<AEnemyCharacter>(
			AEnemyCharacter::StaticClass(),
			SpawnLocation,
			FRotator::ZeroRotator,
			SpawnParams
		);

		if (Enemy)
		{
			UE_LOG(LogTemp, Log, TEXT("Spawned enemy %d at location %s"), i + 1, *SpawnLocation.ToString());
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Spawned %d enemies for level %d"), NumEnemies, CurrentLevel);
}

float AMazeRunnerGameMode::GetCurrentLevelTime() const
{
	return GetWorld()->GetTimeSeconds() - LevelStartTime;
}

int32 AMazeRunnerGameMode::CalculateTimeBonus(float CompletionTime) const
{
	if (CompletionTime >= TargetLevelTime)
	{
		return 0;
	}

	float TimeSaved = TargetLevelTime - CompletionTime;
	return FMath::RoundToInt(TimeSaved * TimeBonusMultiplier);
}

bool AMazeRunnerGameMode::IsPlayerOutsideMaze() const
{
	if (!MazeGenerator)
	{
		return false;
	}

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		return false;
	}

	// Get player location relative to maze
	FVector PlayerLocation = PlayerPawn->GetActorLocation();
	FVector MazeLocation = MazeGenerator->GetActorLocation();
	FVector RelativeLocation = PlayerLocation - MazeLocation;

	// Check if player is outside maze bounds
	float MazeWidth = MazeGenerator->MazeWidth * MazeGenerator->CellSize;
	float MazeHeight = MazeGenerator->MazeHeight * MazeGenerator->CellSize;
	float WallHeight = MazeGenerator->WallHeight;

	// Player needs to be above the wall height and outside the maze bounds
	bool bAboveWalls = RelativeLocation.Z > WallHeight;
	bool bOutsideBounds = RelativeLocation.X < 0 || RelativeLocation.X > MazeWidth ||
	                      RelativeLocation.Y < 0 || RelativeLocation.Y > MazeHeight;

	return bAboveWalls && bOutsideBounds;
}
