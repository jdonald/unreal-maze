#include "PowerUpBase.h"
#include "MazePlayerCharacter.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "UObject/ConstructorHelpers.h"

APowerUpBase::APowerUpBase()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create collision sphere
	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	RootComponent = CollisionSphere;
	CollisionSphere->InitSphereRadius(50.0f);
	CollisionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionSphere->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	// Setup overlap events
	CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &APowerUpBase::OnOverlapBegin);

	// Create mesh component
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Create rotating movement
	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovement"));
	RotatingMovement->RotationRate = FRotator(0.0f, RotationSpeed, 0.0f);

	BobbingTime = 0.0f;
}

void APowerUpBase::BeginPlay()
{
	Super::BeginPlay();

	InitialLocation = GetActorLocation();
}

void APowerUpBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Bobbing animation
	BobbingTime += DeltaTime * BobbingSpeed;
	float BobOffset = FMath::Sin(BobbingTime) * BobbingAmount;
	FVector NewLocation = InitialLocation + FVector(0.0f, 0.0f, BobOffset);
	SetActorLocation(NewLocation);
}

void APowerUpBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor)
	{
		return;
	}

	// Check if player picked up the power-up
	AMazePlayerCharacter* Player = Cast<AMazePlayerCharacter>(OtherActor);
	if (Player)
	{
		// Give power-up to player
		switch (PowerUpType)
		{
		case EPowerUpType::SuperJump:
			Player->AddSuperJump();
			UE_LOG(LogTemp, Log, TEXT("Player picked up Super Jump!"));
			break;

		case EPowerUpType::FlashBomb:
			Player->AddFlashBomb();
			UE_LOG(LogTemp, Log, TEXT("Player picked up Flash Bomb!"));
			break;
		}

		// Destroy power-up
		Destroy();
	}
}
