#include "BaseCharacter.h"

#include "../Components/AttributeComponent.h"
#include "../Items/Weapons/Weapon.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"

DEFINE_LOG_CATEGORY(LogBaseCharacter);

ABaseCharacter::ABaseCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	Attributes = CreateDefaultSubobject<UAttributeComponent>(TEXT("Attributes"));
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();

	InitMontageSectionCount(AttackMontage, AttackMontageSectionCount);
	InitMontageSectionCount(DeathMontage, DeathMontageSectionCount);
}

void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

bool ABaseCharacter::IsAlive() const
{
	check(Attributes);
	return Attributes->IsAlive();
}

#pragma region Weapon

FName ABaseCharacter::GetWeaponSocketName() const
{
	return TEXT("WeaponSocket");
}

void ABaseCharacter::EquipWeapon(AWeapon* Weapon)
{
	check(Weapon);

	if (IsValid(CurrentWeapon))
	{
		CurrentWeapon->Drop(this);
	}

	CurrentWeapon = Weapon;
}

#pragma endregion Weapon

#pragma region Attack

bool ABaseCharacter::CanAttack() const
{
	return false;
}

void ABaseCharacter::Attack()
{
}

void ABaseCharacter::StartAttack()
{
	check(CurrentWeapon);
	CurrentWeapon->EnableWeaponCollision(true);
}

void ABaseCharacter::EndAttack()
{
	if (IsValid(CurrentWeapon))
	{
		CurrentWeapon->EnableWeaponCollision(false);
	}
}

void ABaseCharacter::OnAttackAnimationStart()
{
	bPlayingAttackAnimation = true;
}

void ABaseCharacter::OnAttackAnimationEnd()
{
	bPlayingAttackAnimation = false;
}

bool ABaseCharacter::IsPlayingAttackAnimation() const
{
	return bPlayingAttackAnimation;
}

void ABaseCharacter::PlayAttackMontage()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	check(AnimInstance);
	check(AttackMontage);

	AnimInstance->Montage_Play(AttackMontage, AttackRate);

	const FName SectionName = GetRandomAttackMontageSection();
	AnimInstance->Montage_JumpToSection(SectionName, AttackMontage);
}

void ABaseCharacter::StopAttackMontage()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	check(AnimInstance);
	check(AttackMontage);

	AnimInstance->Montage_Stop(0.25f, AttackMontage);
}

#pragma endregion Attack

#pragma region Death

void ABaseCharacter::PlayDeathMontage()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	check(AnimInstance);
	check(DeathMontage);

	AnimInstance->Montage_Play(DeathMontage);

	const FName SectionName = GetRandomDeathMontageSection();
	AnimInstance->Montage_JumpToSection(SectionName, DeathMontage);
}

FName ABaseCharacter::GetRandomDeathMontageSection()
{
	check(DeathMontage);
	check(DeathMontageSectionCount > 0);

	const int32 SectionIndex = FMath::RandRange(0, DeathMontageSectionCount - 1);
	const FName SectionName = DeathMontage->GetSectionName(SectionIndex);

	TEnumAsByte<EDeathPose> Pose(SectionIndex);
	DeathPose = Pose;

	return SectionName;
}

void ABaseCharacter::Die()
{
	PlayDeathMontage();

	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

#pragma endregion Death

#pragma region Utils

void ABaseCharacter::InitMontageSectionCount(UAnimMontage* AnimMontage, int32& SectionCount)
{
	check(AnimMontage);

	SectionCount = 0;
	bool ValidSectionIndex = AnimMontage->IsValidSectionIndex(SectionCount);
	while (ValidSectionIndex)
	{
		++SectionCount;
		ValidSectionIndex = AnimMontage->IsValidSectionIndex(SectionCount);
	}

	check(SectionCount > 0);
}

#pragma endregion Utils

#pragma region Hit

void ABaseCharacter::GetHit_Implementation(const FVector& ImpactLocation, AActor* Hitter)
{
	check(Hitter);

	if (IsAlive())
	{
		const FName SectionName = GetHitReactSectionName(Hitter->GetActorLocation());
		PlayHitReactMontage(SectionName);
	}

	StopAttackMontage();
	EndAttack();
	PlayHitSound(ImpactLocation);
	SpawnHitParticles(ImpactLocation);
}

float ABaseCharacter::TakeDamage(float DamageAmount,
                                  const FDamageEvent& DamageEvent,
                                  AController* EventInstigator,
                                  AActor* DamageCauser)
{
	check(Attributes);
	Attributes->ReceiveDamage(DamageAmount);
	return DamageAmount;
}

void ABaseCharacter::PlayHitReactMontage(const FName& SectionName)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	check(AnimInstance);
	check(HitReactMontage);

	AnimInstance->Montage_Play(HitReactMontage);
	AnimInstance->Montage_JumpToSection(SectionName, HitReactMontage);
}

FName ABaseCharacter::GetHitReactSectionName(const FVector& ImpactLocation) const
{
	const FVector ActorLocation = GetActorLocation();

	// Flatten the impact location to the actor's Z plane so the dot/cross product
	// is computed purely in the horizontal plane — avoids vertical bias.
	const FVector PlanarImpactLocation(ImpactLocation.X, ImpactLocation.Y, ActorLocation.Z);
	const FVector ToImpactLocation = (PlanarImpactLocation - ActorLocation).GetSafeNormal();
	const FVector ForwardVec = GetActorForwardVector();

	// Dot product in range [-1, 1]: positive = front, negative = back.
	const float DotProduct = FVector::DotProduct(ForwardVec, ToImpactLocation);

	if (DotProduct >= 0.5f)
	{
		return TEXT("Front");
	}
	
	if (DotProduct <= -0.5f)
	{
		return TEXT("Back");
	}

	// Distinguish left from right via the cross product Z component.
	// In Unreal's left-handed coordinate system, Z > 0 means "to the right" of Forward.
	const FVector CrossProduct = FVector::CrossProduct(ForwardVec, ToImpactLocation);
	return CrossProduct.Z > 0.0f ? TEXT("Right") : TEXT("Left");
}

void ABaseCharacter::PlayHitSound(const FVector& Location)
{
	check(HitSound);
	UGameplayStatics::PlaySoundAtLocation(this, HitSound, Location);
}

void ABaseCharacter::SpawnHitParticles(const FVector& Location)
{
	check(HitParticles);
	UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), HitParticles,
	                                         Location, GetActorRotation());
}

#pragma endregion Hit

#pragma region Attack

FName ABaseCharacter::GetRandomAttackMontageSection() const
{
	check(AttackMontage);
	check(AttackMontageSectionCount > 0);

	const int32 SectionIndex = FMath::RandRange(0, AttackMontageSectionCount - 1);
	return AttackMontage->GetSectionName(SectionIndex);
}

#pragma endregion Attack
