#include "BreakableActor.h"

#include "Components/CapsuleComponent.h"
#include "GeometryCollection/GeometryCollectionComponent.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(LogBreakableActor);

ABreakableActor::ABreakableActor()
{
	PrimaryActorTick.bCanEverTick = true;

	GeometryCollection = CreateDefaultSubobject<UGeometryCollectionComponent>(TEXT("GeometryCollection"));
	SetRootComponent(GeometryCollection);
	GeometryCollection->SetGenerateOverlapEvents(true);
	GeometryCollection->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera,
	                                                  ECollisionResponse::ECR_Ignore);
	GeometryCollection->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn,
	                                                  ECollisionResponse::ECR_Ignore);

	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->SetupAttachment(GetRootComponent());
	Capsule->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	// Block pawns so the actor feels solid before it breaks.
	Capsule->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn,
	                                       ECollisionResponse::ECR_Block);
}

void ABreakableActor::BeginPlay()
{
	Super::BeginPlay();

	check(GeometryCollection);
	GeometryCollection->OnChaosBreakEvent.AddDynamic(this, &ThisClass::OnBreak);
}

void ABreakableActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ABreakableActor::GetHit_Implementation(const FVector& ImpactLocation, AActor* Hitter)
{
	// Ignore subsequent hits — the actor is already breaking.
	if (bBroken)
	{
		return;
	}

	bBroken = true;

	UE_LOG(LogBreakableActor, Log, TEXT("%s: Hit by %s — breaking"),
	       *GetName(), Hitter ? *Hitter->GetName() : TEXT("Unknown"));

	// Remove pawn blocking so the character doesn't get stuck in the debris.
	Capsule->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn,
	                                       ECollisionResponse::ECR_Ignore);

	PlayBreakSound();
	SpawnTreasure();
	SetLifeSpan(2.0f);
}

#pragma region BreakEvent

void ABreakableActor::OnBreak(const FChaosBreakEvent& BreakEvent)
{
	// Reserved for future VFX or audio triggers on individual chunk breaks.
}

void ABreakableActor::PlayBreakSound()
{
	check(BreakSound);
	UGameplayStatics::PlaySoundAtLocation(this, BreakSound, GetActorLocation());
}

#pragma endregion BreakEvent

#pragma region Treasure

const TSubclassOf<ATreasure>& ABreakableActor::GetRandomTreasureClass() const
{
	check(TreasureClasses.IsEmpty() == false);

	const int32 TreasureClassIndex = FMath::RandRange(0, TreasureClasses.Num() - 1);
	const TSubclassOf<ATreasure>& TreasureClass = TreasureClasses[TreasureClassIndex];
	check(TreasureClass);

	return TreasureClass;
}

void ABreakableActor::SpawnTreasure()
{
	FActorSpawnParameters SpawnParameters;
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	FVector Location = GetActorLocation();
	Location.Z += TreasureZOffset;

	UWorld* World = GetWorld();
	check(World);

	World->SpawnActor<ATreasure>(GetRandomTreasureClass(), Location, GetActorRotation(),
	                             SpawnParameters);
}

#pragma endregion Treasure
