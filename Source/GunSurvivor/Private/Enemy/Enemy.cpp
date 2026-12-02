// Hungg ne


#include "Enemy/Enemy.h"

#include "Character/Hero/Hero.h"
#include "Kismet/GameplayStatics.h"

void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	if (Hero == nullptr)
	{
		Hero = Cast<AHero>(UGameplayStatics::GetActorOfClass(this, HeroClass));
	}
}
