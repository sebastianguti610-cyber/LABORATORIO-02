// ============================================================
//  EABarco.cpp
// ============================================================
#include "EABarco.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

AEABarco::AEABarco()
{
    VelocidadMovimiento = 200.f;
    TiempoVida = 40.f;
    Tonelaje = 5000.f;
    NivelAgua = 0.f; // Flota en la superficie
}

void AEABarco::ConfigurarMalla()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Malla(
        TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cylinder.Shape_Cylinder'"));
    if (Malla.Succeeded())
    {
        MallaEnemigo->SetStaticMesh(Malla.Object);
        MallaEnemigo->SetRelativeScale3D(FVector(4.f, 2.f, 1.f));
    }
    UE_LOG(LogTemp, Log, TEXT("EABarco [%s] → malla configurada."), *GetName());
}