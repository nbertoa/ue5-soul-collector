#include "PlayerHUD.h"

#include "PlayerOverlay.h"

void APlayerHUD::BeginPlay() {
	Super::BeginPlay();

	UWorld* World = GetWorld();
	check(World);

	APlayerController* Controller = World->GetFirstPlayerController();
	check(Controller);

	check(PlayerOverlayClass);
	PlayerOverlay = CreateWidget<UPlayerOverlay>(Controller,
												 PlayerOverlayClass);
	PlayerOverlay->AddToViewport();
}