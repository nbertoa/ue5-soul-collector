#include "HealthBarWidget.h"

#include "Components/ProgressBar.h"

void UHealthBarWidget::SetPercent(const float Percent) {
    check(HealthBar);

    HealthBar->SetPercent(Percent);
}

