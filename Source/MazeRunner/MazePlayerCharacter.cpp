#include "MazePlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"
#include "EnemyCharacter.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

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

	// Add Input Mapping Context
	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AMazePlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Moving - separate forward/back and left/right for simpler configuration
		EnhancedInputComponent->BindAction(MoveForwardAction, ETriggerEvent::Triggered, this, &AMazePlayerCharacter::MoveForward);
		EnhancedInputComponent->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &AMazePlayerCharacter::MoveRight);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMazePlayerCharacter::Look);

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &AMazePlayerCharacter::StartJump);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &AMazePlayerCharacter::StopJump);

		// Sword Attack
		EnhancedInputComponent->BindAction(SwordAction, ETriggerEvent::Triggered, this, &AMazePlayerCharacter::PerformSwordAttack);

		// Super Jump
		EnhancedInputComponent->BindAction(SuperJumpAction, ETriggerEvent::Triggered, this, &AMazePlayerCharacter::ActivateSuperJump);

		// Flash Bomb
		EnhancedInputComponent->BindAction(FlashBombAction, ETriggerEvent::Triggered, this, &AMazePlayerCharacter::ActivateFlashBomb);
	}
}

void AMazePlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// DEBUG: Automatic movement to test if movement system works
	// Remove this block once input is confirmed working
	{
		// Walk forward
		const FRotator Rotation = Controller ? Controller->GetControlRotation() : GetActorRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(ForwardDirection, 1.0f);

		// Turn left gradually
		AddControllerYawInput(-0.3f);

		// Also test pitch (up/down look)
		AddControllerPitchInput(0.1f);

		// Jump periodically - use LaunchCharacter as alternative test
		static float JumpTimer = 0.0f;
		JumpTimer += DeltaTime;
		if (JumpTimer > 2.0f)
		{
			// Try both methods
			Jump();
			LaunchCharacter(FVector(0, 0, 500.0f), false, true);
			JumpTimer = 0.0f;
			UE_LOG(LogTemp, Warning, TEXT("DEBUG: Attempting jump! IsMovingOnGround=%d, Velocity=%s"),
				GetCharacterMovement()->IsMovingOnGround(),
				*GetVelocity().ToString());
		}

		// Log movement state every second
		static float LogTimer = 0.0f;
		LogTimer += DeltaTime;
		if (LogTimer > 1.0f)
		{
			UE_LOG(LogTemp, Warning, TEXT("DEBUG: Pos=%s, Vel=%s, OnGround=%d, MovementMode=%d"),
				*GetActorLocation().ToString(),
				*GetVelocity().ToString(),
				GetCharacterMovement()->IsMovingOnGround(),
				(int)GetCharacterMovement()->MovementMode.GetValue());
			LogTimer = 0.0f;
		}
	}

	// Update sword attack cooldown
	if (!bCanAttack)
	{
		if (GetWorld()->GetTimeSeconds() - LastSwordAttackTime >= SwordCooldown)
		{
			bCanAttack = true;
		}
	}
}

void AMazePlayerCharacter::MoveForward(const FInputActionValue& Value)
{
	// Input is a 1D axis (positive = forward, negative = backward)
	float MovementValue = Value.Get<float>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(ForwardDirection, MovementValue);
	}
}

void AMazePlayerCharacter::MoveRight(const FInputActionValue& Value)
{
	// Input is a 1D axis (positive = right, negative = left)
	float MovementValue = Value.Get<float>();

	if (Controller != nullptr)
	{
		const FRotator Rotation = Controller->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(RightDirection, MovementValue);
	}
}

void AMazePlayerCharacter::Look(const FInputActionValue& Value)
{
	// Input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	if (Controller != nullptr)
	{
		// Add yaw and pitch input to controller
		AddControllerYawInput(LookAxisVector.X * MouseSensitivity);
		AddControllerPitchInput(LookAxisVector.Y * MouseSensitivity);
	}
}

void AMazePlayerCharacter::StartJump(const FInputActionValue& Value)
{
	Jump();
}

void AMazePlayerCharacter::StopJump(const FInputActionValue& Value)
{
	StopJumping();
}

void AMazePlayerCharacter::PerformSwordAttack(const FInputActionValue& Value)
{
	SwingSword();
}

void AMazePlayerCharacter::ActivateSuperJump(const FInputActionValue& Value)
{
	UseSuperJump();
}

void AMazePlayerCharacter::ActivateFlashBomb(const FInputActionValue& Value)
{
	UseFlashBomb();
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
