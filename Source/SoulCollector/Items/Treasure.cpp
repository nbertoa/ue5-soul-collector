#include "Treasure.h"

#include "../Characters/PlayerCharacter.h"

void ATreasure::BeginPlay() {
	Super::BeginPlay();

	check(ItemMesh);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

#pragma region SphereCollision

void ATreasure::OnSphereCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent,
											  AActor* OtherActor,
											  UPrimitiveComponent* OtherComp,
											  int32 OtherBodyIndex,
											  bool bFromSweep,
											  const FHitResult& SweepResult) {
	check(IsTaken() == false);

	Super::OnSphereCollisionBeginOverlap(OverlappedComponent,
										 OtherActor,
										 OtherComp,
										 OtherBodyIndex,
										 bFromSweep,
										 SweepResult);

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OtherActor);
	if (PlayerCharacter) {
		PlayerCharacter->AddGold(Gold);
		PlayPickupSound();
		SpawnPickupEffect();
		Destroy();
	}
}

void ATreasure::OnSphereCollisionEndOverlap(UPrimitiveComponent* OverlappedComponent,
											AActor* OtherActor,
											UPrimitiveComponent* OtherComp,
											int32 OtherBodyIndex) {

}

#pragma endregion SphereCollision