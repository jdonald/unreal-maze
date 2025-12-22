#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "EnemyCharacter.generated.h"

UCLASS()
class MAZERUNNER_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemyCharacter();

	// Visual mesh
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Enemy")
	UStaticMeshComponent* EnemyMesh;

	// Enemy health
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float MaxHealth = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Enemy")
	float CurrentHealth;

	// Movement speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float MovementSpeed = 400.0f;

	// Patrol speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float PatrolSpeed = 300.0f;

	// Chase speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float ChaseSpeed = 500.0f;

	// Detection range
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float DetectionRange = 800.0f;

	// Contact damage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float ContactDamage = 50.0f;

	// Damage cooldown (to prevent rapid damage)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float DamageCooldown = 1.0f;

	// Power-up drop chances (0-100)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float SuperJumpDropChance = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	float FlashBombDropChance = 15.0f;

	// Score value
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Enemy")
	int32 ScoreValue = 100;

	// Take damage
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void TakeDamageCustom(float Damage, AActor* DamageDealer);

	// Death
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void Die(AActor* Killer);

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
	// AI behavior
	void UpdateAI(float DeltaTime);
	void PatrolBehavior();
	void ChaseBehavior();
	FVector GetRandomPatrolPoint();

	// Current target (player)
	UPROPERTY()
	AActor* CurrentTarget;

	// Last time damage was dealt
	float LastDamageTime;

	// Patrol target
	FVector PatrolTarget;
	float PatrolWaitTime;
	float PatrolWaitTimer;

	// AI state
	bool bIsChasing;
};
