#include "EnemyCharacter.h"
#include "MazePlayerCharacter.h"
#include "PowerUpBase.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "AIController.h"
#include "NavigationSystem.h"
#include "MazeRunnerGameMode.h"

AEnemyCharacter::AEnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Setup capsule collision
	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	GetCapsuleComponent()->SetCollisionResponseToAllChannels(ECR_Block);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	// Setup visual mesh
	EnemyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("EnemyMesh"));
	EnemyMesh->SetupAttachment(RootComponent);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> EnemyMeshAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (EnemyMeshAsset.Succeeded())
	{
		EnemyMesh->SetStaticMesh(EnemyMeshAsset.Object);
		EnemyMesh->SetRelativeScale3D(FVector(0.75f, 0.75f, 1.75f));
		EnemyMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
	}

	// Setup overlap events
	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AEnemyCharacter::OnOverlapBegin);

	// Configure character movement
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);

	// Initialize AI controller
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	// Initialize variables
	CurrentHealth = MaxHealth;
	LastDamageTime = -DamageCooldown;
	PatrolWaitTime = 2.0f;
	PatrolWaitTimer = 0.0f;
	bIsChasing = false;
}

void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;
	PatrolTarget = GetRandomPatrolPoint();
}

void AEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateAI(DeltaTime);
}

void AEnemyCharacter::UpdateAI(float DeltaTime)
{
	// Find player
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		return;
	}

	float DistanceToPlayer = FVector::Dist(GetActorLocation(), PlayerPawn->GetActorLocation());

	// Check if player is in detection range
	if (DistanceToPlayer <= DetectionRange)
	{
		CurrentTarget = PlayerPawn;
		bIsChasing = true;
		ChaseBehavior();
	}
	else
	{
		bIsChasing = false;
		CurrentTarget = nullptr;
		PatrolBehavior();
	}
}

void AEnemyCharacter::PatrolBehavior()
{
	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;

	AAIController* AIController = Cast<AAIController>(GetController());
	if (!AIController)
	{
		return;
	}

	// Check if reached patrol point
	float DistanceToTarget = FVector::Dist(GetActorLocation(), PatrolTarget);
	if (DistanceToTarget < 100.0f)
	{
		// Wait at patrol point
		PatrolWaitTimer += GetWorld()->GetDeltaSeconds();
		if (PatrolWaitTimer >= PatrolWaitTime)
		{
			PatrolTarget = GetRandomPatrolPoint();
			PatrolWaitTimer = 0.0f;
		}
	}
	else
	{
		// Move to patrol point
		AIController->MoveToLocation(PatrolTarget, 50.0f);
	}
}

void AEnemyCharacter::ChaseBehavior()
{
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;

	if (!CurrentTarget)
	{
		return;
	}

	AAIController* AIController = Cast<AAIController>(GetController());
	if (AIController)
	{
		AIController->MoveToActor(CurrentTarget, 50.0f);
	}
}

FVector AEnemyCharacter::GetRandomPatrolPoint()
{
	UNavigationSystemV1* NavSystem = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (NavSystem)
	{
		FNavLocation RandomLocation;
		if (NavSystem->GetRandomPointInNavigableRadius(GetActorLocation(), 1000.0f, RandomLocation))
		{
			return RandomLocation.Location;
		}
	}

	// Fallback: random point around current location
	FVector RandomDirection = FVector(
		FMath::RandRange(-1.0f, 1.0f),
		FMath::RandRange(-1.0f, 1.0f),
		0.0f
	).GetSafeNormal();

	return GetActorLocation() + (RandomDirection * FMath::RandRange(300.0f, 800.0f));
}

void AEnemyCharacter::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor)
	{
		return;
	}

	// Check if overlapped with player
	AMazePlayerCharacter* Player = Cast<AMazePlayerCharacter>(OtherActor);
	if (Player)
	{
		// Apply damage if cooldown has passed
		float CurrentTime = GetWorld()->GetTimeSeconds();
		if (CurrentTime - LastDamageTime >= DamageCooldown)
		{
			Player->TakeDamageCustom(ContactDamage);
			LastDamageTime = CurrentTime;
			UE_LOG(LogTemp, Log, TEXT("Enemy dealt contact damage to player!"));
		}
	}
}

void AEnemyCharacter::TakeDamageCustom(float Damage, AActor* DamageDealer)
{
	CurrentHealth -= Damage;
	UE_LOG(LogTemp, Log, TEXT("Enemy took %.1f damage! Health: %.1f"), Damage, CurrentHealth);

	if (CurrentHealth <= 0.0f)
	{
		Die(DamageDealer);
	}
}

void AEnemyCharacter::Die(AActor* Killer)
{
	UE_LOG(LogTemp, Log, TEXT("Enemy died!"));

	// Award score to player
	AMazePlayerCharacter* Player = Cast<AMazePlayerCharacter>(Killer);
	if (Player)
	{
		AMazeRunnerGameMode* GameMode = Cast<AMazeRunnerGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
		if (GameMode)
		{
			GameMode->AddScore(ScoreValue);
		}

		// Check for power-up drops
		float RandValue = FMath::RandRange(0.0f, 100.0f);
		if (RandValue < SuperJumpDropChance)
		{
			// Drop super jump
			FVector DropLocation = GetActorLocation();
			FActorSpawnParameters SpawnParams;
			APowerUpBase* PowerUp = GetWorld()->SpawnActor<APowerUpBase>(APowerUpBase::StaticClass(), DropLocation, FRotator::ZeroRotator, SpawnParams);
			if (PowerUp)
			{
				PowerUp->PowerUpType = EPowerUpType::SuperJump;
			}
		}
		else if (RandValue < SuperJumpDropChance + FlashBombDropChance)
		{
			// Drop flash bomb
			FVector DropLocation = GetActorLocation();
			FActorSpawnParameters SpawnParams;
			APowerUpBase* PowerUp = GetWorld()->SpawnActor<APowerUpBase>(APowerUpBase::StaticClass(), DropLocation, FRotator::ZeroRotator, SpawnParams);
			if (PowerUp)
			{
				PowerUp->PowerUpType = EPowerUpType::FlashBomb;
			}
		}
	}

	// Destroy enemy
	Destroy();
}
