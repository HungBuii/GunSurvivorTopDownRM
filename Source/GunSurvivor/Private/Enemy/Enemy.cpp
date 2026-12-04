// Hungg ne


#include "Enemy/Enemy.h"

#include "Character/Hero/Hero.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"

void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	if (Hero == nullptr)
	{
		Hero = Cast<AHero>(UGameplayStatics::GetActorOfClass(this, HeroClass));
	}
	
	GetCapsuleComponent()->OnComponentBeginOverlap.AddDynamic(this, &AEnemy::OverlapBegin);
}

void AEnemy::FollowTarget()
{
	FVector HeroLocation = Hero->GetActorLocation();
	FVector CurrentLocation = GetActorLocation();
	FVector DistanceToMove = HeroLocation - CurrentLocation;
	DistanceToMove.Normalize();
	FVector NewLocation = CurrentLocation + (DistanceToMove * Speed * GetWorld()->GetDeltaSeconds());
	SetActorLocation(NewLocation);
}

void AEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (Hero != nullptr)
	{
		FollowTarget();
	}
}

void AEnemy::OverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
	int OtherBodyIndex, bool FromSweep, const FHitResult& SweepResult)
{
	if (OtherActor == Hero && Hero->IsStillAlive())
	{
		UE_LOG(LogTemp, Log, TEXT("OtherActor: %s"), *OtherActor->GetName());
		Hero->TakeDamage();
	}
	
}
