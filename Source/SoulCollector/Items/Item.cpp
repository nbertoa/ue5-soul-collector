#include "Item.h"

#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"

DEFINE_LOG_CATEGORY(LogItem);

AItem::AItem()
{
	PrimaryActorTick.bCanEverTick = true;

	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ItemMesh"));
	ItemMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetRootComponent(ItemMesh);

	SphereCollision = CreateDefaultSubobject<USphereComponent>(TEXT("SphereCollision"));
	SphereCollision->SetupAttachment(GetRootComponent());

	ItemEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("ItemEffect"));
	ItemEffect->SetupAttachment(GetRootComponent());
}

void AItem::BeginPlay()
{
	Super::BeginPlay();

	SphereCollision->OnComponentBeginOverlap.AddDynamic(
		this, &ThisClass::OnSphereCollisionBeginOverlap);
	SphereCollision->OnComponentEndOverlap.AddDynamic(
		this, &ThisClass::OnSphereCollisionEndOverlap);
}

void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	RunningTime += DeltaTime;

	if (ItemState == EItemState::EIS_Hovering)
	{
		const FVector DeltaLocation(0.0f, 0.0f, TransformedSin());
		AddActorWorldOffset(DeltaLocation);
	}
}

void AItem::Take(ABaseCharacter* BaseCharacter)
{
	ItemState = EItemState::EIS_Taken;
	DisableSphereCollision();
	DisableItemEffect();
}

void AItem::Drop(ABaseCharacter* BaseCharacter)
{
	ItemState = EItemState::EIS_Hovering;
	EnableSphereCollision();
	EnableItemEffect();
}

#pragma region Effects

void AItem::EnableItemEffect()
{
	check(ItemEffect);
	ItemEffect->Activate();
}

void AItem::DisableItemEffect()
{
	check(ItemEffect);
	ItemEffect->Deactivate();
}

void AItem::SpawnPickupEffect()
{
	if (!IsValid(PickupEffect))
	{
		return;
	}

	UNiagaraFunctionLibrary::SpawnSystemAtLocation(this, PickupEffect, GetActorLocation());
}

#pragma endregion Effects

#pragma region Sounds

void AItem::PlayPickupSound()
{
	check(PickupSound);

	UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
}

#pragma endregion Sounds

#pragma region Movement

float AItem::TransformedSin()
{
	return Amplitude * FMath::Sin(RunningTime * Frequency);
}

float AItem::TransformedCos()
{
	return Amplitude * FMath::Cos(RunningTime * Frequency);
}

#pragma endregion Movement

#pragma region SphereCollision

void AItem::OnSphereCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent,
                                           AActor* OtherActor,
                                           UPrimitiveComponent* OtherComp,
                                           int32 OtherBodyIndex,
                                           bool bFromSweep,
                                           const FHitResult& SweepResult)
{
}

void AItem::OnSphereCollisionEndOverlap(UPrimitiveComponent* OverlappedComponent,
                                         AActor* OtherActor,
                                         UPrimitiveComponent* OtherComp,
                                         int32 OtherBodyIndex)
{
}

void AItem::EnableSphereCollision()
{
	check(SphereCollision);
	SphereCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void AItem::DisableSphereCollision()
{
	check(SphereCollision);
	SphereCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

#pragma endregion SphereCollision
