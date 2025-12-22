#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MazeRunnerHUD.generated.h"

UCLASS()
class MAZERUNNER_API AMazeRunnerHUD : public AHUD
{
	GENERATED_BODY()

public:
	AMazeRunnerHUD();

	// Font for HUD text
	UPROPERTY()
	UFont* HUDFont;

	// Draw the HUD
	virtual void DrawHUD() override;

protected:
	virtual void BeginPlay() override;

private:
	void DrawHealthBar();
	void DrawScore();
	void DrawLevelInfo();
	void DrawPowerUps();
	void DrawCrosshair();
	void DrawCompass();
};
