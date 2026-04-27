#include "Weapon.h"

#include "../../Characters/BaseCharacter.h"
#include "../../Characters/PlayerCharacter.h"
#include "../../Enemy/Enemy.h"
#include "../../Interfaces/HitInterface.h"
#include "../../Utils/DebugUtils.h"
#include "Components/BoxComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"

DEFINE_LOG_CATEGORY(LogWeapon);

AWeapon::AWeapon()
{
	WeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponBox"));
	WeaponBox->SetupAttachment(GetRootComponent());
	EnableWeaponCollision(false);
	WeaponBox->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	// Ignore pawns so the weapon doesn't block movement while swinging.
	WeaponBox->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn,
	                                         ECollisionResponse::ECR_Ignore);

	WeaponBoxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("WeaponBoxTraceStart"));
	WeaponBoxTraceStart->SetupAttachment(GetRootComponent());
	WeaponBoxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("WeaponBoxTraceEnd"));
	WeaponBoxTraceEnd->SetupAttachment(GetRootComponent());
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();

	check(WeaponBox);
	WeaponBox->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnWeaponBoxBeginOverlap);
	WeaponBox->OnComponentEndOverlap.AddDynamic(this, &ThisClass::OnWeaponBoxEndOverlap);
}

void AWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AWeapon::Take(ABaseCharacter* BaseCharacter)
{
	check(IsTaken() == false);

	Super::Take(BaseCharacter);

	check(BaseCharacter);
	check(AttachmentOwner == nullptr);
	AttachmentOwner = BaseCharacter->GetMesh();
	check(AttachmentOwner);
	AttachToSocket(BaseCharacter->GetWeaponSocketName());

	PlayPickupSound();

	BaseCharacter->EquipWeapon(this);
	SetOwner(BaseCharacter);
	SetInstigator(BaseCharacter);

	UE_LOG(LogWeapon, Log, TEXT("%s: Taken by %s"),
	       *GetName(), *BaseCharacter->GetName());
}

void AWeapon::Drop(ABaseCharacter* BaseCharacter)
{
	check(IsTaken());

	check(ItemMesh);
	const FDetachmentTransformRules DetachmentTransformRules(EDetachmentRule::KeepWorld, false);
	ItemMesh->DetachFromComponent(DetachmentTransformRules);

	EnableWeaponCollision(false);

	check(AttachmentOwner);
	AttachmentOwner = nullptr;

	SetOwner(nullptr);
	SetInstigator(nullptr);

	Super::Drop(BaseCharacter);

	UE_LOG(LogWeapon, Log, TEXT("%s: Dropped"), *GetName());
}

void AWeapon::AttachToSocket(const FName& SocketName)
{
	check(IsTaken());
	check(ItemMesh);
	check(AttachmentOwner);

	FAttachmentTransformRules AttachmentTransformRules(EAttachmentRule::SnapToTarget, true);
	ItemMesh->AttachToComponent(AttachmentOwner, AttachmentTransformRules, SocketName);
}

void AWeapon::EnableWeaponCollision(const bool bEnable)
{
	check(WeaponBox);

	const ECollisionEnabled::Type CollisionEnabled = bEnable
		? ECollisionEnabled::QueryOnly
		: ECollisionEnabled::NoCollision;

	WeaponBox->SetCollisionEnabled(CollisionEnabled);

	// Clear the hit-deduplication list whenever collision is disabled (end of swing).
	if (bEnable == false)
	{
		ActorsToIgnoreInBoxTrace.Empty();
	}
}

#pragma region WeaponSphere

void AWeapon::OnSphereCollisionBeginOverlap(UPrimitiveComponent* OverlappedComponent,
                                             AActor* OtherActor,
                                             UPrimitiveComponent* OtherComp,
                                             int32 OtherBodyIndex,
                                             bool bFromSweep,
                                             const FHitResult& SweepResult)
{
	check(IsTaken() == false);

	Super::OnSphereCollisionBeginOverlap(OverlappedComponent, OtherActor,
	                                     OtherComp, OtherBodyIndex,
	                                     bFromSweep, SweepResult);

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OtherActor);
	if (PlayerCharacter)
	{
		PlayerCharacter->SetOverlappingItem(this);
	}
}

void AWeapon::OnSphereCollisionEndOverlap(UPrimitiveComponent* OverlappedComponent,
                                           AActor* OtherActor,
                                           UPrimitiveComponent* OtherComp,
                                           int32 OtherBodyIndex)
{
	Super::OnSphereCollisionEndOverlap(OverlappedComponent, OtherActor,
	                                   OtherComp, OtherBodyIndex);

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(OtherActor);
	if (PlayerCharacter)
	{
		PlayerCharacter->ClearOverlappingItem(this);
	}
}

#pragma endregion WeaponSphere

#pragma region WeaponBox

bool AWeapon::OverlappedItself(AActor* OtherActor) const
{
	return AttachmentOwner->GetOwner() == OtherActor;
}

bool AWeapon::EnemyHitEnemy(AActor* OtherActor) const
{
	return
		Cast<AEnemy>(AttachmentOwner->GetOwner()) != nullptr &&
		Cast<AEnemy>(OtherActor) != nullptr;
}

bool AWeapon::HitAliveCharacter(AActor* OtherActor) const
{
	ABaseCharacter* Character = Cast<ABaseCharacter>(OtherActor);

	return
		OtherActor != nullptr &&
		(Character == nullptr ||
		(Character && Character->IsAlive()));
}

void AWeapon::OnWeaponBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent,
                                       AActor* OtherActor,
                                       UPrimitiveComponent* OtherComp,
                                       int32 OtherBodyIndex,
                                       bool bFromSweep,
                                       const FHitResult& SweepResult)
{
	check(AttachmentOwner);

	if (OverlappedItself(OtherActor) || HitAliveCharacter(OtherActor) == false)
	{
		return;
	}

	const FHitResult HitResult = GetWeaponBoxTrace();
	AActor* HitActor = HitResult.GetActor();

	if (EnemyHitEnemy(HitActor))
	{
		return;
	}

	// Prevent hitting the same actor more than once per attack swing.
	ActorsToIgnoreInBoxTrace.AddUnique(HitActor);

	const FVector& ImpactPoint = HitResult.ImpactPoint;

	// Trigger field system destruction effect at the impact point.
	CreateFields(ImpactPoint);

	UGameplayStatics::ApplyDamage(HitActor, Damage,
	                              GetInstigator()->GetController(),
	                              this, UDamageType::StaticClass());

	IHitInterface* HitInterfaceActor = Cast<IHitInterface>(HitActor);
	if (HitInterfaceActor)
	{
		HitInterfaceActor->Execute_GetHit(HitActor, ImpactPoint, GetOwner());
	}

	UE_LOG(LogWeapon, Log, TEXT("%s: Hit %s for %.1f damage"),
	       *GetName(), HitActor ? *HitActor->GetName() : TEXT("None"), Damage);
}

void AWeapon::OnWeaponBoxEndOverlap(UPrimitiveComponent* OverlappedComponent,
                                     AActor* OtherActor,
                                     UPrimitiveComponent* OtherComp,
                                     int32 OtherBodyIndex)
{
	check(AttachmentOwner);
}

FHitResult AWeapon::GetWeaponBoxTrace()
{
	check(WeaponBoxTraceStart);
	const FVector Start = WeaponBoxTraceStart->GetComponentLocation();
	check(WeaponBoxTraceEnd);
	const FVector End = WeaponBoxTraceEnd->GetComponentLocation();

	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(this);
	ActorsToIgnore.AddUnique(GetOwner());

	for (AActor* Actor : ActorsToIgnoreInBoxTrace)
	{
		ActorsToIgnore.AddUnique(Actor);
	}

	FHitResult HitResult;
	UKismetSystemLibrary::BoxTraceSingle(this, Start, End,
	                                     BoxTraceExtent,
	                                     WeaponBoxTraceStart->GetComponentRotation(),
	                                     ETraceTypeQuery::TraceTypeQuery1, // Visibility channel
	                                     false,
	                                     ActorsToIgnore,
	                                     EDrawDebugTrace::None,
	                                     HitResult,
	                                     true);
	return HitResult;
}

#pragma endregion WeaponBox
