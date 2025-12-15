#include "MazePlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "EnemyCharacter.h"

AMazePlayerCharacter::AMazePlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Setup capsule collision
	GetCapsuleComponent()->InitCapsuleSize(42.0f, 96.0f);

	// Create first person camera
	FirstPersonCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
	FirstPersonCamera->SetupAttachment(GetCapsuleComponent());
	FirstPersonCamera->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
	FirstPersonCamera->bUsePawnControlRotation = true;

	// Configure character movement
	GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
	GetCharacterMovement()->JumpZVelocity = NormalJumpVelocity;
	GetCharacterMovement()->AirControl = 0.2f;

	// Don't rotate character with camera
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = true;
	bUseControllerRotationRoll = false;

	// Initialize variables
	CurrentHealth = MaxHealth;
	LastSwordAttackTime = 0.0f;
	bCanAttack = true;
}

void AMazePlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;
	SpawnLocation = GetActorLocation();
	SpawnRotation = GetActorRotation();
}

void AMazePlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Movement bindings
	PlayerInputComponent->BindAxis("MoveForward", this, &AMazePlayerCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &AMazePlayerCharacter::MoveRight);

	// Look bindings
	PlayerInputComponent->BindAxis("LookUp", this, &AMazePlayerCharacter::LookUp);
	PlayerInputComponent->BindAxis("Turn", this, &AMazePlayerCharacter::Turn);

	// Jump bindings
	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &AMazePlayerCharacter::StartJump);
	PlayerInputComponent->BindAction("Jump", IE_Released, this, &AMazePlayerCharacter::StopJump);

	// Sword attack binding (Ctrl)
	PlayerInputComponent->BindAction("SwingSword", IE_Pressed, this, &AMazePlayerCharacter::SwingSword);

	// Power-up bindings
	PlayerInputComponent->BindAction("UseSuperJump", IE_Pressed, this, &AMazePlayerCharacter::UseSuperJump);
	PlayerInputComponent->BindAction("UseFlashBomb", IE_Pressed, this, &AMazePlayerCharacter::UseFlashBomb);
}

void AMazePlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Update sword attack cooldown
	if (!bCanAttack)
	{
		if (GetWorld()->GetTimeSeconds() - LastSwordAttackTime >= SwordCooldown)
		{
			bCanAttack = true;
		}
	}
}

void AMazePlayerCharacter::MoveForward(float Value)
{
	if (Value != 0.0f)
	{
		// Get forward direction
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		AddMovementInput(Direction, Value);
	}
}

void AMazePlayerCharacter::MoveRight(float Value)
{
	if (Value != 0.0f)
	{
		// Get right direction
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		AddMovementInput(Direction, Value);
	}
}

void AMazePlayerCharacter::LookUp(float Value)
{
	if (Value != 0.0f)
	{
		AddControllerPitchInput(Value * MouseSensitivity);
	}
}

void AMazePlayerCharacter::Turn(float Value)
{
	if (Value != 0.0f)
	{
		AddControllerYawInput(Value * MouseSensitivity);
	}
}

void AMazePlayerCharacter::StartJump()
{
	Jump();
}

void AMazePlayerCharacter::StopJump()
{
	StopJumping();
}

void AMazePlayerCharacter::SwingSword()
{
	if (!bCanAttack)
	{
		return;
	}

	bCanAttack = false;
	LastSwordAttackTime = GetWorld()->GetTimeSeconds();

	// Perform line trace for sword hit detection
	FVector CameraLocation = FirstPersonCamera->GetComponentLocation();
	FVector CameraForward = FirstPersonCamera->GetForwardVector();
	FVector TraceEnd = CameraLocation + (CameraForward * SwordRange);

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(
		HitResult,
		CameraLocation,
		TraceEnd,
		ECC_Pawn,
		QueryParams
	);

	// Debug visualization
	DrawDebugLine(GetWorld(), CameraLocation, TraceEnd, FColor::Red, false, 0.5f, 0, 2.0f);

	if (bHit)
	{
		AActor* HitActor = HitResult.GetActor();
		if (HitActor)
		{
			// Check if we hit an enemy
			AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(HitActor);
			if (Enemy)
			{
				Enemy->TakeDamageCustom(SwordDamage, this);
				UE_LOG(LogTemp, Log, TEXT("Sword hit enemy!"));
			}
		}
	}

	UE_LOG(LogTemp, Log, TEXT("Sword swing!"));
}

void AMazePlayerCharacter::AddSuperJump()
{
	SuperJumpCharges++;
	UE_LOG(LogTemp, Log, TEXT("Super Jump added! Total: %d"), SuperJumpCharges);
}

void AMazePlayerCharacter::AddFlashBomb()
{
	FlashBombCharges++;
	UE_LOG(LogTemp, Log, TEXT("Flash Bomb added! Total: %d"), FlashBombCharges);
}

void AMazePlayerCharacter::UseSuperJump()
{
	if (SuperJumpCharges > 0 && GetCharacterMovement()->IsMovingOnGround())
	{
		SuperJumpCharges--;
		LaunchCharacter(FVector(0, 0, SuperJumpVelocity), false, true);
		UE_LOG(LogTemp, Log, TEXT("Super Jump used! Remaining: %d"), SuperJumpCharges);
	}
}

void AMazePlayerCharacter::UseFlashBomb()
{
	if (FlashBombCharges > 0)
	{
		FlashBombCharges--;

		// Find all enemies in radius
		TArray<AActor*> FoundActors;
		UGameplayStatics::GetAllActorsOfClass(GetWorld(), AEnemyCharacter::StaticClass(), FoundActors);

		int32 EnemiesKilled = 0;
		FVector PlayerLocation = GetActorLocation();

		for (AActor* Actor : FoundActors)
		{
			AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(Actor);
			if (Enemy)
			{
				float Distance = FVector::Dist(PlayerLocation, Enemy->GetActorLocation());
				if (Distance <= FlashBombRadius)
				{
					Enemy->TakeDamageCustom(9999.0f, this);  // Instant kill
					EnemiesKilled++;
				}
			}
		}

		// Visual effect (debug sphere)
		DrawDebugSphere(GetWorld(), PlayerLocation, FlashBombRadius, 32, FColor::Yellow, false, 1.0f, 0, 5.0f);

		UE_LOG(LogTemp, Log, TEXT("Flash Bomb used! Killed %d enemies. Remaining: %d"), EnemiesKilled, FlashBombCharges);
	}
}

void AMazePlayerCharacter::TakeDamageCustom(float Damage)
{
	CurrentHealth -= Damage;
	UE_LOG(LogTemp, Warning, TEXT("Player took %.1f damage! Health: %.1f"), Damage, CurrentHealth);

	if (CurrentHealth <= 0.0f)
	{
		Die();
	}
}

void AMazePlayerCharacter::Die()
{
	UE_LOG(LogTemp, Warning, TEXT("Player died!"));

	if (bCanRespawn)
	{
		// Respawn after short delay
		FTimerHandle RespawnTimer;
		GetWorld()->GetTimerManager().SetTimer(RespawnTimer, this, &AMazePlayerCharacter::Respawn, 2.0f, false);
	}
}

void AMazePlayerCharacter::Respawn()
{
	CurrentHealth = MaxHealth;
	SetActorLocation(SpawnLocation);
	SetActorRotation(SpawnRotation);

	UE_LOG(LogTemp, Log, TEXT("Player respawned!"));
}
