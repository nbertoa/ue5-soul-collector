#include "PlayerOverlay.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UPlayerOverlay::SetHealthBarPercent(const float Percent) {
	check(HealthProgressBar);
	HealthProgressBar->SetPercent(Percent);
}

void UPlayerOverlay::SetStaminaBarPercent(const float Percent) {
	check(StaminaProgressBar);
	StaminaProgressBar->SetPercent(Percent);
}

void UPlayerOverlay::SetGoldCount(const int32 Count) {
	check(GoldCount);
	
	const FString String = FString::Printf(TEXT("%d"), Count);
	const FText Text = FText::FromString(String);
	GoldCount->SetText(Text);
}

void UPlayerOverlay::SetSoulCount(const int32 Count) {
	check(SoulCount);
	
	const FString String = FString::Printf(TEXT("%d"), Count);
	const FText Text = FText::FromString(String);
	SoulCount->SetText(Text);
}