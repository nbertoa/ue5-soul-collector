#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthBarWidget.generated.h"

UCLASS()
class SOULCOLLECTOR_API UHealthBarWidget : public UUserWidget {
	GENERATED_BODY()

public:
	void SetPercent(const float Percent);

private:
	UPROPERTY(meta = (BindWidget))
		class UProgressBar* HealthBar{ nullptr };
};
