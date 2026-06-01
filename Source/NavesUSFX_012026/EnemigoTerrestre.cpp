// ============================================================
//  EnemigoTerrestre.cpp
// ============================================================
#include "EnemigoTerrestre.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEnemigoTerrestre::AEnemigoTerrestre()
{
    VelocidadMovimiento = 400.f;
    TiempoVida = 25.f;

    // Moverse al nivel del suelo
    LimiteMin.Z = 0.f;
    LimiteMax.Z = 0.f;
}

void AEnemigoTerrestre::BeginPlay()
{
    // Asegurar Z = 0 (suelo)
    FVector Pos = GetActorLocation();
    Pos.Z = 0.f;
    SetActorLocation(Pos);

    Super::BeginPlay();

    UE_LOG(LogTemp, Log,
        TEXT("AEnemigoTerrestre [%s] → blindaje=%s tripulantes=%d"),
        *GetName(),
        bTieneBlindaje ? TEXT("Sí") : TEXT("No"),
        NumTripulantes);
}

void AEnemigoTerrestre::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
    }
}