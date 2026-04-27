#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerOverlay.generated.h"

UCLASS()
class SOULCOLLECTOR_API UPlayerOverlay : public UUserWidget {
	GENERATED_BODY()
public:

	void SetHealthBarPercent(const float Percent);
	void SetStaminaBarPercent(const float Percent);
	void SetGoldCount(const int32 Count);
	void SetSoulCount(const int32 Count);

private:
	UPROPERTY(meta = (BindWidget))
		class UProgressBar* HealthProgressBar{ nullptr };

	UPROPERTY(meta = (BindWidget))
		class UProgressBar* StaminaProgressBar{ nullptr };

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* GoldCount{ nullptr };

	UPROPERTY(meta = (BindWidget))
		class UTextBlock* SoulCount{ nullptr };
};