#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "InputActionValue.h"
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

	// Enhanced Input
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;

	// Movement - separate 1D axes for simpler IMC configuration
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveForwardAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveRightAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* JumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* SwordAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* SuperJumpAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* FlashBombAction;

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

	UFUNCTION(BlueprintCallable, Category = "GamePlay")
	void SetSpawnLocation(FVector Location, FRotator Rotation);

protected:
	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

public:
	virtual void Tick(float DeltaTime) override;

private:
	// Enhanced Input callback functions
	void MoveForward(const FInputActionValue& Value);
	void MoveRight(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartJump(const FInputActionValue& Value);
	void StopJump(const FInputActionValue& Value);
	void PerformSwordAttack(const FInputActionValue& Value);
	void ActivateSuperJump(const FInputActionValue& Value);
	void ActivateFlashBomb(const FInputActionValue& Value);

	// Sword attack timer
	float LastSwordAttackTime;
	bool bCanAttack;

	// Initial spawn location
	FVector SpawnLocation;
	FRotator SpawnRotation;
};
