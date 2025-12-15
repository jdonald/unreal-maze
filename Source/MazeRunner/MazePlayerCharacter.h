#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MazePlayerCharacter.generated.h"

UCLASS()
class MAZERUNNER_API AMazePlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AMazePlayerCharacter();

	// Camera component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* FirstPersonCamera;

	// Movement speed
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MovementSpeed = 600.0f;

	// Jump height (doesn't clear hedge)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float NormalJumpVelocity = 500.0f;

	// Super jump height (clears hedge)
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SuperJumpVelocity = 1200.0f;

	// Mouse sensitivity
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Camera")
	float MouseSensitivity = 1.0f;

	// Sword attack range
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float SwordRange = 200.0f;

	// Sword attack damage
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float SwordDamage = 100.0f;

	// Sword attack cooldown
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float SwordCooldown = 0.5f;

	// Flash bomb radius
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PowerUps")
	float FlashBombRadius = 1000.0f;

	// Power-up counts
	UPROPERTY(BlueprintReadOnly, Category = "PowerUps")
	int32 SuperJumpCharges = 0;

	UPROPERTY(BlueprintReadOnly, Category = "PowerUps")
	int32 FlashBombCharges = 0;

	// Player health
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth = 100.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	float CurrentHealth;

	// Respawn on death
	UPROPERTY(BlueprintReadWrite, Category = "GamePlay")
	bool bCanRespawn = true;

	// Functions to add power-ups
	UFUNCTION(BlueprintCallable, Category = "PowerUps")
	void AddSuperJump();

	UFUNCTION(BlueprintCallable, Category = "PowerUps")
	void AddFlashBomb();

	// Use power-ups
	UFUNCTION(BlueprintCallable, Category = "PowerUps")
	void UseSuperJump();

	UFUNCTION(BlueprintCallable, Category = "PowerUps")
	void UseFlashBomb();

	// Sword attack
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SwingSword();

	// Take damage
	UFUNCTION(BlueprintCallable, Category = "Health")
	void TakeDamageCustom(float Damage);

	// Death and respawn
	UFUNCTION(BlueprintCallable, Category = "Health")
	void Die();

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Respawn();

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	// Input functions
	void MoveForward(float Value);
	void MoveRight(float Value);
	void LookUp(float Value);
	void Turn(float Value);
	void StartJump();
	void StopJump();

	// Sword attack timer
	float LastSwordAttackTime;
	bool bCanAttack;

	// Initial spawn location
	FVector SpawnLocation;
	FRotator SpawnRotation;
};
