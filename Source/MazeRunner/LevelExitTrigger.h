#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "LevelExitTrigger.generated.h"

UCLASS()
class MAZERUNNER_API ALevelExitTrigger : public AActor
{
	GENERATED_BODY()

public:
	ALevelExitTrigger();

	// Visual mesh
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* MeshComponent;

	// Trigger box
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UBoxComponent* TriggerBox;

	// Rotating movement
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class URotatingMovementComponent* RotatingMovement;

	// Rotation speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "LevelExit")
	float RotationSpeed = 45.0f;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// Collision handler
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);
};
