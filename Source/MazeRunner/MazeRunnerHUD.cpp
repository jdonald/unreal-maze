#include "MazeRunnerHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Font.h"
#include "CanvasItem.h"
#include "UObject/ConstructorHelpers.h"
#include "MazePlayerCharacter.h"
#include "MazeRunnerGameMode.h"
#include "MazeGenerator.h"
#include "Kismet/GameplayStatics.h"

AMazeRunnerHUD::AMazeRunnerHUD()
{
	// Find default font
	static ConstructorHelpers::FObjectFinder<UFont> Font(TEXT("/Engine/EngineFonts/Roboto"));
	if (Font.Succeeded())
	{
		HUDFont = Font.Object;
	}
}

void AMazeRunnerHUD::BeginPlay()
{
	Super::BeginPlay();
}

void AMazeRunnerHUD::DrawHUD()
{
	Super::DrawHUD();

	if (!Canvas)
	{
		return;
	}

	DrawCrosshair();
	DrawHealthBar();
	DrawScore();
	DrawLevelInfo();
	DrawPowerUps();
	DrawCompass();
}

void AMazeRunnerHUD::DrawCrosshair()
{
	// Draw simple crosshair in center of screen
	float CenterX = Canvas->SizeX / 2.0f;
	float CenterY = Canvas->SizeY / 2.0f;
	float CrosshairSize = 10.0f;
	float CrosshairThickness = 2.0f;

	// Horizontal line
	DrawLine(
		CenterX - CrosshairSize, CenterY,
		CenterX + CrosshairSize, CenterY,
		FLinearColor::Green, CrosshairThickness
	);

	// Vertical line
	DrawLine(
		CenterX, CenterY - CrosshairSize,
		CenterX, CenterY + CrosshairSize,
		FLinearColor::Green, CrosshairThickness
	);
}

void AMazeRunnerHUD::DrawHealthBar()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		return;
	}

	AMazePlayerCharacter* Player = Cast<AMazePlayerCharacter>(PlayerPawn);
	if (!Player)
	{
		return;
	}

	// Health bar dimensions
	float BarWidth = 200.0f;
	float BarHeight = 20.0f;
	float BarX = 20.0f;
	float BarY = Canvas->SizeY - 40.0f;

	// Background
	DrawRect(FLinearColor::Black, BarX - 2, BarY - 2, BarWidth + 4, BarHeight + 4);

	// Health bar
	float HealthPercentage = Player->CurrentHealth / Player->MaxHealth;
	FLinearColor HealthColor = HealthPercentage > 0.5f ? FLinearColor::Green :
		(HealthPercentage > 0.25f ? FLinearColor(1.0f, 1.0f, 0.0f) : FLinearColor::Red);

	DrawRect(HealthColor, BarX, BarY, BarWidth * HealthPercentage, BarHeight);

	// Health text
	FString HealthText = FString::Printf(TEXT("Health: %.0f / %.0f"), Player->CurrentHealth, Player->MaxHealth);
	DrawText(HealthText, FLinearColor::White, BarX, BarY - 20.0f, HUDFont, 1.0f, false);
}

void AMazeRunnerHUD::DrawScore()
{
	AMazeRunnerGameMode* GameMode = Cast<AMazeRunnerGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	if (!GameMode)
	{
		return;
	}

	FString ScoreText = FString::Printf(TEXT("Score: %d"), GameMode->CurrentScore);
	DrawText(ScoreText, FLinearColor::White, 20.0f, 20.0f, HUDFont, 1.5f, false);
}

void AMazeRunnerHUD::DrawLevelInfo()
{
	AMazeRunnerGameMode* GameMode = Cast<AMazeRunnerGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	if (!GameMode)
	{
		return;
	}

	// Level number
	FString LevelText = FString::Printf(TEXT("Level: %d"), GameMode->CurrentLevel);
	DrawText(LevelText, FLinearColor::White, 20.0f, 60.0f, HUDFont, 1.2f, false);

	// Time
	float CurrentTime = GameMode->GetCurrentLevelTime();
	int32 Minutes = FMath::FloorToInt(CurrentTime / 60.0f);
	int32 Seconds = FMath::FloorToInt(CurrentTime) % 60;
	FString TimeText = FString::Printf(TEXT("Time: %02d:%02d"), Minutes, Seconds);
	DrawText(TimeText, FLinearColor::White, 20.0f, 90.0f, HUDFont, 1.0f, false);
}

void AMazeRunnerHUD::DrawPowerUps()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (!PlayerPawn)
	{
		return;
	}

	AMazePlayerCharacter* Player = Cast<AMazePlayerCharacter>(PlayerPawn);
	if (!Player)
	{
		return;
	}

	float StartY = 140.0f;
	float LineHeight = 30.0f;

	// Super Jump
	FString SuperJumpText = FString::Printf(TEXT("Super Jumps: %d [Q]"), Player->SuperJumpCharges);
	FLinearColor SuperJumpColor = Player->SuperJumpCharges > 0 ? FLinearColor(0.0f, 1.0f, 1.0f) : FLinearColor(0.5f, 0.5f, 0.5f);
	DrawText(SuperJumpText, SuperJumpColor, 20.0f, StartY, HUDFont, 1.0f, false);

	// Flash Bomb
	FString FlashBombText = FString::Printf(TEXT("Flash Bombs: %d [E]"), Player->FlashBombCharges);
	FLinearColor FlashBombColor = Player->FlashBombCharges > 0 ? FLinearColor(1.0f, 1.0f, 0.0f) : FLinearColor(0.5f, 0.5f, 0.5f);
	DrawText(FlashBombText, FlashBombColor, 20.0f, StartY + LineHeight, HUDFont, 1.0f, false);
}

void AMazeRunnerHUD::DrawCompass()
{
	AMazeRunnerGameMode* GameMode = Cast<AMazeRunnerGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);

	if (!GameMode || !GameMode->MazeGenerator || !PlayerPawn)
	{
		return;
	}

	FVector ExitLocation = GameMode->MazeGenerator->GetExitLocation();
	FVector PlayerLocation = PlayerPawn->GetActorLocation();
	FRotator PlayerRotation = PlayerPawn->GetActorRotation();

	// Calculate direction to exit
	FVector DirectionToExit = ExitLocation - PlayerLocation;
	DirectionToExit.Z = 0.0f; // Ignore height difference
	DirectionToExit.Normalize();

	// Calculate angle difference (Yaw)
	float TargetYaw = DirectionToExit.Rotation().Yaw;
	float PlayerYaw = PlayerRotation.Yaw;
	float DeltaYaw = TargetYaw - PlayerYaw;

	// Normalize angle to -180 to 180
	DeltaYaw = FRotator::NormalizeAxis(DeltaYaw);

	// Compass position (Top Right)
	float CompassRadius = 40.0f;
	float CenterX = Canvas->SizeX - CompassRadius - 30.0f;
	float CenterY = CompassRadius + 30.0f;

	// Draw compass circle background
	DrawRect(FLinearColor(0.0f, 0.0f, 0.0f, 0.5f), CenterX - CompassRadius, CenterY - CompassRadius, CompassRadius * 2, CompassRadius * 2);

	// Draw N, S, E, W letters
	// We need to rotate these based on player rotation so "N" is always North world-space?
	// User request: "If the user is facing toward the exit, the compass arrow would thus be 'up'."
	// This implies the arrow rotates relative to the HUD "Up". 
	// The compass circle represents the world relative to the player? Or the player relative to the world?
	// Request: "whenever the user turns, the arrow on the compass will rotate too."
	// Request: "If the user is facing toward the exit, the compass arrow would thus be 'up'."
	// This means the arrow points to the destination relative to the player's forward vector.

	// Convert angle to radians for screen coordinates
	// Screen Y is Down. 0 degrees (Up) corresponds to -Y.
	// 90 degrees (Right) corresponds to +X.
	float AngleRad = FMath::DegreesToRadians(DeltaYaw - 90.0f); // -90 offset because 0 deg is usually Right in math, but we want 0 deg Delta to be Up (-Y)

	float ArrowLength = CompassRadius * 0.8f;
	float EndX = CenterX + FMath::Cos(AngleRad) * ArrowLength;
	float EndY = CenterY + FMath::Sin(AngleRad) * ArrowLength;

	// Draw arrow line
	DrawLine(CenterX, CenterY, EndX, EndY, FLinearColor::Yellow, 3.0f);

	// Draw tip of arrow
	float TipSize = 10.0f;
	float TipAngle1 = AngleRad + FMath::DegreesToRadians(150.0f);
	float TipAngle2 = AngleRad - FMath::DegreesToRadians(150.0f);

	DrawLine(EndX, EndY, EndX + FMath::Cos(TipAngle1) * TipSize, EndY + FMath::Sin(TipAngle1) * TipSize, FLinearColor::Yellow, 3.0f);
	DrawLine(EndX, EndY, EndX + FMath::Cos(TipAngle2) * TipSize, EndY + FMath::Sin(TipAngle2) * TipSize, FLinearColor::Yellow, 3.0f);

	// Label
	DrawText(TEXT("EXIT"), FLinearColor::Yellow, CenterX - 15.0f, CenterY + CompassRadius + 5.0f, HUDFont, 0.8f, false);
}
