#include "Soul.h"

#include "../Characters/PlayerCharacter.h"
#include "Kismet/KismetSystemLibrary.h"

DEFINE_LOG_CATEGORY(LogSoul);

void ASoul::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Drift upward until the soul reaches its hover height above the ground.
	const double LocationZ = GetActorLocation().Z;
	if (LocationZ > DesiredZ)
	{
		const FVector DeltaLocation = FVector(0.0f, 0.0f, DriftRate * DeltaTime);
		AddActorWorldOffset(DeltaLocation);
	}
}

void ASoul::BeginPlay()
{
	Super::BeginPlay();

	InitDesiredZ();
}

void ASoul::OnSphereCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent,
                                          AActor* OtherActor,
                                          UPrimitiveComponent* OtherComp,
                                          int32 OtherBodyIndex,
                                          bool bFromSweep,
                                          const FHitResult& SweepResult)
{
	Super::OnSphereCollisionBeginOverlap(OverlappedComponent, OtherActor,
	                                     OtherComp, OtherBodyIndex,
	                                     bFromSweep, SweepResult);

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OtherActor);
	if (PlayerCharacter)
	{
		PlayerCharacter->AddSoul();
		PlayPickupSound();
		SpawnPickupEffect();
		Destroy();
	}
}

void ASoul::InitDesiredZ()
{
	const FVector Start = GetActorLocation();
	// Cast downward 2000 cm to find the floor beneath the soul's spawn point.
	const FVector End = Start - FVector(0.0f, 0.0f, 2000.f);

	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(EObjectTypeQuery::ObjectTypeQuery1); // WorldStatic

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(GetOwner());

	FHitResult HitResult;
	UKismetSystemLibrary::LineTraceSingleForObjects(this, Start, End,
	                                               ObjectTypes, false,
	                                               ActorsToIgnore,
	                                               EDrawDebugTrace::None,
	                                               HitResult, true);

	// Hover 50 cm above the detected floor; falls back to 0 if nothing was hit.
	DesiredZ = HitResult.ImpactPoint.Z + 50.0f;

	UE_LOG(LogSoul, Log, TEXT("%s: DesiredZ initialized to %.1f"),
	       *GetName(), DesiredZ);
}
