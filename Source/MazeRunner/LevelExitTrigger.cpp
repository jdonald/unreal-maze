#include "LevelExitTrigger.h"
#include "MazePlayerCharacter.h"
#include "MazeRunnerGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Kismet/GameplayStatics.h"

ALevelExitTrigger::ALevelExitTrigger()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create trigger box
	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent = TriggerBox;
	TriggerBox->InitBoxExtent(FVector(100.0f, 100.0f, 100.0f));
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	// Setup overlap events
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ALevelExitTrigger::OnOverlapBegin);

	// Create mesh component
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Create rotating movement
	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovement"));
	RotatingMovement->RotationRate = FRotator(0.0f, RotationSpeed, 0.0f);
}

void ALevelExitTrigger::BeginPlay()
{
	Super::BeginPlay();
}

void ALevelExitTrigger::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ALevelExitTrigger::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor)
	{
		return;
	}

	// Check if player reached the exit
	AMazePlayerCharacter* Player = Cast<AMazePlayerCharacter>(OtherActor);
	if (Player)
	{
		AMazeRunnerGameMode* GameMode = Cast<AMazeRunnerGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
		if (GameMode)
		{
			GameMode->CompleteLevel();
		}

		UE_LOG(LogTemp, Log, TEXT("Player reached level exit!"));
	}
}
