#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PowerUpBase.generated.h"

UENUM(BlueprintType)
enum class EPowerUpType : uint8
{
	SuperJump UMETA(DisplayName = "Super Jump"),
	FlashBomb UMETA(DisplayName = "Flash Bomb")
};

UCLASS()
class MAZERUNNER_API APowerUpBase : public AActor
{
	GENERATED_BODY()

public:
	APowerUpBase();

	// Visual mesh
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* MeshComponent;

	// Collision sphere
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USphereComponent* CollisionSphere;

	// Rotating movement
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class URotatingMovementComponent* RotatingMovement;

	// Power-up type
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerUp")
	EPowerUpType PowerUpType;

	// Rotation speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerUp")
	float RotationSpeed = 90.0f;

	// Bobbing animation
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerUp")
	float BobbingSpeed = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerUp")
	float BobbingAmount = 20.0f;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// Collision handler
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

private:
	FVector InitialLocation;
	float BobbingTime;
};
