#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "HealthBarComponent.generated.h"

/**
 * Widget component that wraps UHealthBarWidget and exposes a simple SetPercent API.
 * Caches the widget pointer after the first retrieval to avoid repeated casts.
 */
UCLASS()
class SOULCOLLECTOR_API UHealthBarComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	/** Updates the health bar fill percentage. Value should be in [0, 1]. */
	void SetPercent(const float Percent);

private:
	/** Returns the cached health bar widget, casting and caching on first call. */
	class UHealthBarWidget* GetHealthBarWidget();

	TObjectPtr<UHealthBarWidget> HealthBarWidget;
};
