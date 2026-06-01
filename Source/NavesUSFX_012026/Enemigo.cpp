// Copyright Epic Games, Inc. All Rights Reserved.
// ============================================================
//  Enemigo.cpp  –  Implementación de la clase base
// ============================================================

#include "Enemigo.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"

// ────────────────────────────────────────────────────────────
//  Constructor
// ────────────────────────────────────────────────────────────
AEnemigo::AEnemigo()
{
    PrimaryActorTick.bCanEverTick = true;

    MallaEnemigo = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaEnemigo"));
    RootComponent = MallaEnemigo;
    MallaEnemigo->SetCollisionProfileName(TEXT("OverlapAll"));
}

// ────────────────────────────────────────────────────────────
//  BeginPlay
// ────────────────────────────────────────────────────────────
void AEnemigo::BeginPlay()
{
    Super::BeginPlay();

    // Permitir que cada subclase cargue su malla específica
    ConfigurarMalla();

    // Generar la ruta de patrullaje
    GenerarWaypoints();

    // ── Iniciar el timer de vida ──────────────────────────
    // Cuando TiempoVida expire, OnTiempoVidaExpirado se ejecuta UNA vez.
    if (TiempoVida > 0.f)
    {
        GetWorldTimerManager().SetTimer(
            TimerHandle_Vida,          // handle para poder cancelarlo
            this,
            &AEnemigo::OnTiempoVidaExpirado,
            TiempoVida,                // delay en segundos
            false);                    // bLoop = false → solo una ejecución

        UE_LOG(LogTemp, Log,
            TEXT("AEnemigo [%s] cuadrilla=%d → vivirá %.1f s."),
            *GetName(), (int32)Cuadrilla, TiempoVida);
    }
}

// ────────────────────────────────────────────────────────────
//  Tick
// ────────────────────────────────────────────────────────────
void AEnemigo::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (PuntosRuta.Num() == 0) { return; }

    const FVector UbicacionActual = GetActorLocation();
    const FVector UbicacionDestino = PuntosRuta[IndiceActual];
    const float   Distancia = FVector::Dist(UbicacionActual, UbicacionDestino);

    if (Distancia <= Tolerancia)
    {
        // Waypoint alcanzado → siguiente (cíclico)
        IndiceActual = (IndiceActual + 1) % PuntosRuta.Num();
    }
    else
    {
        const FVector Direccion = (UbicacionDestino - UbicacionActual).GetSafeNormal();
        const FVector NuevaPosicion = UbicacionActual + Direccion * VelocidadMovimiento * DeltaTime;
        const FRotator NuevaRotacion = Direccion.Rotation();
        SetActorLocationAndRotation(NuevaPosicion, NuevaRotacion);
    }
}

// ────────────────────────────────────────────────────────────
//  ConfigurarMalla  (virtual, sin-op en la base)
// ────────────────────────────────────────────────────────────
void AEnemigo::ConfigurarMalla()
{
    // Las subclases concretas cargan aquí su StaticMesh específico.
    // La clase base no carga nada para no sobreescribir la subclase.
}

// ────────────────────────────────────────────────────────────
//  MorirControlado
// ────────────────────────────────────────────────────────────
void AEnemigo::MorirControlado()
{
    // Cancelar el timer si todavía está activo (evitar doble disparo)
    GetWorldTimerManager().ClearTimer(TimerHandle_Vida);

    // Notificar a todos los oyentes (p.ej. el GameMode)
    OnEnemigoDead.Broadcast(this);

    UE_LOG(LogTemp, Log,
        TEXT("AEnemigo [%s] cuadrilla=%d → murió y notificó."),
        *GetName(), (int32)Cuadrilla);

    // Destruir el actor
    Destroy();
}

// ────────────────────────────────────────────────────────────
//  OnTiempoVidaExpirado  (callback del TimerHandle_Vida)
// ────────────────────────────────────────────────────────────
void AEnemigo::OnTiempoVidaExpirado()
{
    UE_LOG(LogTemp, Log,
        TEXT("AEnemigo [%s] → TimerHandle expiró (%.1f s). Destruyendo..."),
        *GetName(), TiempoVida);

    MorirControlado();
}

// ────────────────────────────────────────────────────────────
//  GenerarWaypoints
// ────────────────────────────────────────────────────────────
void AEnemigo::GenerarWaypoints()
{
    PuntosRuta.Empty();
    const float AlturaFija = GetActorLocation().Z;

    for (int32 i = 0; i < NumWaypoints; ++i)
    {
        const float X = FMath::RandRange(LimiteMin.X, LimiteMax.X);
        const float Y = FMath::RandRange(LimiteMin.Y, LimiteMax.Y);
        PuntosRuta.Add(FVector(X, Y, AlturaFija));
    }

    IndiceActual = 0;

    UE_LOG(LogTemp, Log,
        TEXT("AEnemigo [%s] → %d waypoints generados."),
        *GetName(), PuntosRuta.Num());
}