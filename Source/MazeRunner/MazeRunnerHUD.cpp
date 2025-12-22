#include "MazeRunnerHUD.h"
#include "Engine/Canvas.h"
#include "Engine/Font.h"
#include "CanvasItem.h"
#include "UObject/ConstructorHelpers.h"
#include "MazePlayerCharacter.h"
#include "MazeRunnerGameMode.h"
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
