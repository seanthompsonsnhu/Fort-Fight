// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerChar.h"
#include "Weapon.h"

// Sets default values
APlayerChar::APlayerChar()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

    bUseControllerRotationYaw = true;
    GetCharacterMovement()->bOrientRotationToMovement = false;

    // Mesh
    CharacterMesh = GetMesh();
    CharacterMesh->SetupAttachment(RootComponent);

    // Camera boom
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 300.f;
    CameraBoom->bUsePawnControlRotation = true;

    // Camera
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom);
    FollowCamera->bUsePawnControlRotation = false;
}

void APlayerChar::Move(const FInputActionValue& Value)
{
    // 2D Vector of movement values returned from the input action
    const FVector2D MovementValue = Value.Get<FVector2D>();

    // Check if the controller posessing this Actor is valid
    if (Controller)
    {
        // Add left and right movement
        const FVector Right = GetActorRightVector();
        AddMovementInput(Right, MovementValue.X);

        // Add forward and back movement
        const FVector Forward = GetActorForwardVector();
        AddMovementInput(Forward, MovementValue.Y);
    }
}

void APlayerChar::Look(const FInputActionValue& Value)
{
    const FVector2D LookAxisValue = Value.Get<FVector2D>();

    if (Controller)
    {
        AddControllerYawInput(LookAxisValue.X);
        AddControllerPitchInput(LookAxisValue.Y);
    }
}

// Called when the game starts or when spawned
void APlayerChar::BeginPlay()
{
	Super::BeginPlay();
	
    check(GEngine != nullptr);

    // Get the player controller for this character
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        // Get the enhanced input local player subsystem and add a new input mapping context to it
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            Subsystem->AddMappingContext(ThirdPersonContext, 0);
        }
    }
    // Display a debug message for five seconds. 
    // The -1 "Key" value argument prevents the message from being updated or refreshed.
    GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, TEXT("We are using PlayerChar."));

    if (GunClass)
    {
        Gun = GetWorld()->SpawnActor<AWeapon>(GunClass);
        Gun->AttachToComponent(GetMesh(), FAttachmentTransformRules::SnapToTargetNotIncludingScale, TEXT("WeaponSocket"));
        Gun->SetOwner(this);
    }
}

// Called every frame
void APlayerChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APlayerChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        // Bind Movement Actions
        EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerChar::Move);

        // Bind Look Actions
        EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerChar::Look);

        // Bind Jump Actions
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
        EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);

    }

    PlayerInputComponent->BindAction("Fire", IE_Pressed, this, &APlayerChar::PullTrigger);
}

void APlayerChar::PullTrigger()
{
    if (Gun)
    {
        Gun->Fire();
    }
}