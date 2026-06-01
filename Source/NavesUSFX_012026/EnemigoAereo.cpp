// ============================================================
//  EnemigoAereo.cpp
// ============================================================
#include "EnemigoAereo.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEnemigoAereo::AEnemigoAereo()
{
    // Velocidad base mayor para unidades aéreas
    VelocidadMovimiento = 750.f;
    TiempoVida = 20.f;
}

void AEnemigoAereo::BeginPlay()
{
    // Posicionar en la altura de vuelo antes de generar waypoints
    FVector Pos = GetActorLocation();
    Pos.Z = AlturaVuelo;
    SetActorLocation(Pos);

    // Waypoints también a la misma altura
    LimiteMin.Z = AlturaVuelo;
    LimiteMax.Z = AlturaVuelo;

    Super::BeginPlay();

    UE_LOG(LogTemp, Log,
        TEXT("AEnemigoAereo [%s] → altura de vuelo = %.0f"),
        *GetName(), AlturaVuelo);
}

void AEnemigoAereo::ConfigurarMalla()
{
    // Malla placeholder compartida por todas las unidades aéreas.
    // Las subclases concretas sobreescriben este método con su propia malla.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
    }
}