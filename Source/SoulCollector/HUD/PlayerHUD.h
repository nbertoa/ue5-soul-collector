#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "PlayerHUD.generated.h"

/**
 * Custom HUD that creates and owns the UPlayerOverlay widget on BeginPlay.
 * The overlay is added to viewport and accessible via GetPlayerOverlay().
 */
UCLASS()
class SOULCOLLECTOR_API APlayerHUD : public AHUD
{
	GENERATED_BODY()

public:
	/** Returns the player overlay widget created in BeginPlay. */
	class UPlayerOverlay* GetPlayerOverlay() const { return PlayerOverlay.Get(); }

protected:
	void BeginPlay() override;

private:
	/** Blueprint subclass of UPlayerOverlay to instantiate at game start. */
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<class UPlayerOverlay> PlayerOverlayClass;

	TObjectPtr<UPlayerOverlay> PlayerOverlay;
};
