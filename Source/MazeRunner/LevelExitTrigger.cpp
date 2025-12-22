#include "LevelExitTrigger.h"
#include "MazePlayerCharacter.h"
#include "MazeRunnerGameMode.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

ALevelExitTrigger::ALevelExitTrigger()
{
	PrimaryActorTick.bCanEverTick = true;

	// Create trigger box
	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	RootComponent = TriggerBox;
	TriggerBox->InitBoxExtent(FVector(100.0f, 100.0f, 150.0f));
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	TriggerBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	TriggerBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	// Setup overlap events
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ALevelExitTrigger::OnOverlapBegin);

	// Create mesh component (flag pole)
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	// Load cylinder mesh for flag pole
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMeshAsset(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMeshAsset.Succeeded())
	{
		MeshComponent->SetStaticMesh(CylinderMeshAsset.Object);
		// Make it tall and thin like a flag pole
		MeshComponent->SetRelativeScale3D(FVector(0.2f, 0.2f, 3.0f));
		MeshComponent->SetRelativeLocation(FVector(0.0f, 0.0f, 150.0f));
	}

	// Create a bright green material
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> GreenMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial"));
	if (GreenMaterial.Succeeded())
	{
		MeshComponent->SetMaterial(0, GreenMaterial.Object);
	}

	// Create rotating movement
	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovement"));
	RotatingMovement->RotationRate = FRotator(0.0f, RotationSpeed, 0.0f);
}

void ALevelExitTrigger::BeginPlay()
{
	Super::BeginPlay();

	// Create a bright green dynamic material instance
	if (MeshComponent && MeshComponent->GetStaticMesh())
	{
		UMaterialInstanceDynamic* DynamicMaterial = UMaterialInstanceDynamic::Create(MeshComponent->GetMaterial(0), this);
		if (DynamicMaterial)
		{
			// Set bright green color
			DynamicMaterial->SetVectorParameterValue(FName("Color"), FLinearColor(0.0f, 1.0f, 0.0f, 1.0f));
			MeshComponent->SetMaterial(0, DynamicMaterial);
		}
		else
		{
			// Fallback: create a simple green material
			UMaterialInterface* Material = MeshComponent->GetMaterial(0);
			if (Material)
			{
				UMaterialInstanceDynamic* FallbackMaterial = UMaterialInstanceDynamic::Create(Material, this);
				FallbackMaterial->SetVectorParameterValue(FName("BaseColor"), FLinearColor(0.0f, 1.0f, 0.0f, 1.0f));
				MeshComponent->SetMaterial(0, FallbackMaterial);
			}
		}
	}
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
