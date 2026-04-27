#include "HealthBarComponent.h"

#include "HealthBarWidget.h"

void UHealthBarComponent::SetPercent(const float Percent) {
    GetHealthBarWidget()->SetPercent(Percent);
}

class UHealthBarWidget* UHealthBarComponent::GetHealthBarWidget() {
    if (HealthBarWidget == nullptr) {
        UUserWidget* UserWidget = GetUserWidgetObject();
        HealthBarWidget = Cast<UHealthBarWidget>(UserWidget);
        check(HealthBarWidget);
    }

    return HealthBarWidget;
}

