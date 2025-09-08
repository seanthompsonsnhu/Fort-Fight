// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Kismet/GameplayStatics.h"
#include "Weapon.generated.h"

UCLASS()
class FORT_FIGHT_API AWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWeapon();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USkeletalMeshComponent* GunMesh;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    USceneComponent* MuzzleLocation;

    /** Maximum range of the gun */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gun")
    float MaxRange = 10000.0f;

    /** Damage per hit */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gun")
    float Damage = 10.0f;

    /** Sound effect for firing */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gun")
    USoundBase* FireSound;

    /** Particle effect for muzzle flash */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gun")
    UParticleSystem* MuzzleFlash;

    /** Particle effect for impact */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Gun")
    UParticleSystem* ImpactEffect;

    UFUNCTION(BlueprintCallable, Category = "Gun")
    void Fire();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:

    bool GunTrace(FHitResult& Hit, FVector& ShotDirection);
    AController* GetOwnerController() const;

};
