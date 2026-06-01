// ============================================================
//  NavesUSFX_012026GameMode.cpp
//
//  Flujo de cuadrillas:
//
//  BeginPlay
//    └─► SpawnearCuadrilla(Roster1, C1)   → VivosC1 = N
//
//  Cada enemigo tiene un TimerHandle_Vida (en AEnemigo).
//  Al expirar → AEnemigo::MorirControlado()
//    └─► Broadcast OnEnemigoDead
//          └─► GameMode::OnEnemigoMuerto()
//                ├─ Decrementa VivosC1 / VivosC2
//                └─ Si VivosC1 == 0 y C2 no activa
//                     └─► SpawnearCuadrilla(Roster2, C2)
// ============================================================

#include "NavesUSFX_012026GameMode.h"
#include "NavesUSFX_012026Pawn.h"
#include "Engine/World.h"
#include "Math/UnrealMathUtility.h"

// Clases concretas (necesarias para el roster por defecto)
#include "EAHelicoptero.h"
#include "EAAvion.h"
#include "EADron.h"
#include "ETSoldado.h"
#include "ETTanque.h"
#include "ETCamion.h"
#include "ETBlindado.h"
#include "EABarco.h"
#include "EALancha.h"
#include "EAMotoAcuatica.h"

// ────────────────────────────────────────────────────────────
//  Constructor
// ────────────────────────────────────────────────────────────
ANavesUSFX_012026GameMode::ANavesUSFX_012026GameMode()
{
    DefaultPawnClass = ANavesUSFX_012026Pawn::StaticClass();
}

// ────────────────────────────────────────────────────────────
//  BeginPlay
// ────────────────────────────────────────────────────────────
void ANavesUSFX_012026GameMode::BeginPlay()
{
    Super::BeginPlay();

    // Si el diseñador no configuró los rosters en el editor,
    // usamos los valores por defecto con una unidad de cada tipo.
    if (RosterCuadrilla1.Num() == 0 || RosterCuadrilla2.Num() == 0)
    {
        InicializarRosterPorDefecto();
    }

    // Lanzar Cuadrilla 1 inmediatamente
    SpawnearCuadrilla(RosterCuadrilla1, ECuadrilla::Cuadrilla1);

    UE_LOG(LogTemp, Log,
        TEXT("GameMode → Cuadrilla 1 activa con %d enemigos. "
            "Cuadrilla 2 esperando..."), VivosC1);
}

// ────────────────────────────────────────────────────────────
//  SpawnearCuadrilla
// ────────────────────────────────────────────────────────────
void ANavesUSFX_012026GameMode::SpawnearCuadrilla(
    const TArray<FCuadrillaEntry>& Roster,
    ECuadrilla IdCuadrilla)
{
    UWorld* Mundo = GetWorld();
    if (!Mundo) { return; }

    FActorSpawnParameters Params;
    Params.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    int32 SpawneadosOk = 0;

    for (const FCuadrillaEntry& Entry : Roster)
    {
        if (!Entry.ClaseEnemigo) { continue; }

        AEnemigo* Nuevo = Mundo->SpawnActor<AEnemigo>(
            Entry.ClaseEnemigo,
            Entry.PosicionSpawn,
            FRotator::ZeroRotator,
            Params);

        if (!Nuevo) { continue; }

        // ── Asignar cuadrilla ──────────────────────────────
        Nuevo->Cuadrilla = IdCuadrilla;

        // ── Sobreescribir parámetros si el roster los especifica ──
        if (Entry.TiempoVida > 0.f)
        {
            Nuevo->TiempoVida = Entry.TiempoVida;
        }
        if (Entry.Velocidad > 0.f)
        {
            Nuevo->VelocidadMovimiento = Entry.Velocidad;
        }

        // ── Escuchar el evento de muerte ───────────────────
        Nuevo->OnEnemigoDead.AddDynamic(
            this, &ANavesUSFX_012026GameMode::OnEnemigoMuerto);

        // ── Registrar en la lista correcta ─────────────────
        if (IdCuadrilla == ECuadrilla::Cuadrilla1)
        {
            ListaVivosC1.Add(Nuevo);
            ++VivosC1;
        }
        else
        {
            ListaVivosC2.Add(Nuevo);
            ++VivosC2;
        }

        ++SpawneadosOk;

        UE_LOG(LogTemp, Log,
            TEXT("GameMode: [C%d] spawneado %s en (%.0f,%.0f,%.0f) vida=%.1fs vel=%.0f"),
            (int32)IdCuadrilla,
            *Nuevo->GetName(),
            Entry.PosicionSpawn.X,
            Entry.PosicionSpawn.Y,
            Entry.PosicionSpawn.Z,
            Nuevo->TiempoVida,
            Nuevo->VelocidadMovimiento);
    }

    UE_LOG(LogTemp, Log,
        TEXT("GameMode: Cuadrilla %d → %d / %d unidades spawneadas."),
        (int32)IdCuadrilla, SpawneadosOk, Roster.Num());
}

// ────────────────────────────────────────────────────────────
//  OnEnemigoMuerto  (delegate callback)
// ────────────────────────────────────────────────────────────
void ANavesUSFX_012026GameMode::OnEnemigoMuerto(AEnemigo* EnemigoMuerto)
{
    if (!EnemigoMuerto) { return; }

    const ECuadrilla Cual = EnemigoMuerto->Cuadrilla;

    if (Cual == ECuadrilla::Cuadrilla1)
    {
        ListaVivosC1.RemoveSingle(EnemigoMuerto);
        VivosC1 = ListaVivosC1.Num();

        UE_LOG(LogTemp, Log,
            TEXT("GameMode: Cuadrilla 1 → queda(n) %d vivo(s)."), VivosC1);

        // ── ¿Última baja de la Cuadrilla 1? ────────────────
        if (VivosC1 <= 0 && !bCuadrilla2Activa)
        {
            bCuadrilla2Activa = true;
            UE_LOG(LogTemp, Warning,
                TEXT("GameMode: ¡Cuadrilla 1 eliminada! → Lanzando Cuadrilla 2..."));

            SpawnearCuadrilla(RosterCuadrilla2, ECuadrilla::Cuadrilla2);
        }
    }
    else if (Cual == ECuadrilla::Cuadrilla2)
    {
        ListaVivosC2.RemoveSingle(EnemigoMuerto);
        VivosC2 = ListaVivosC2.Num();

        UE_LOG(LogTemp, Log,
            TEXT("GameMode: Cuadrilla 2 → queda(n) %d vivo(s)."), VivosC2);

        if (VivosC2 <= 0)
        {
            UE_LOG(LogTemp, Warning,
                TEXT("GameMode: ¡Cuadrilla 2 eliminada! Partida ganada."));
            // Aquí podrías emitir un evento de "victoria"
        }
    }
}

// ────────────────────────────────────────────────────────────
//  InicializarRosterPorDefecto
//  Cuadrilla 1: aérea + terrestre  (6 unidades)
//  Cuadrilla 2: acuática + mixta   (7 unidades)
// ────────────────────────────────────────────────────────────
void ANavesUSFX_012026GameMode::InicializarRosterPorDefecto()
{
    RosterCuadrilla1.Empty();
    RosterCuadrilla2.Empty();

    // ── Cuadrilla 1 ────────────────────────────────────────
    //  EA = Enemigo Aéreo   ET = Enemigo Terrestre

    auto Agregar1 = [&](TSubclassOf<AEnemigo> Clase,
        FVector Pos, float Vida, float Vel)
        {
            FCuadrillaEntry E;
            E.ClaseEnemigo = Clase;
            E.PosicionSpawn = Pos;
            E.TiempoVida = Vida;
            E.Velocidad = Vel;
            RosterCuadrilla1.Add(E);
        };

    Agregar1(AEAHelicoptero::StaticClass(), FVector(500, 300, 400), 20.f, 600.f);
    Agregar1(AEAAvion::StaticClass(), FVector(-500, 600, 800), 14.f, 950.f);
    Agregar1(AEADron::StaticClass(), FVector(200, -400, 250), 12.f, 480.f);
    Agregar1(AETSoldado::StaticClass(), FVector(-300, 200, 0), 20.f, 340.f);
    Agregar1(AETTanque::StaticClass(), FVector(700, -300, 0), 35.f, 220.f);
    Agregar1(AETCamion::StaticClass(), FVector(-600, -500, 0), 22.f, 430.f);

    // ── Cuadrilla 2 ────────────────────────────────────────
    //  EA(ac) = Enemigo Acuático   ET = Terrestre blindado

    auto Agregar2 = [&](TSubclassOf<AEnemigo> Clase,
        FVector Pos, float Vida, float Vel)
        {
            FCuadrillaEntry E;
            E.ClaseEnemigo = Clase;
            E.PosicionSpawn = Pos;
            E.TiempoVida = Vida;
            E.Velocidad = Vel;
            RosterCuadrilla2.Add(E);
        };

    Agregar2(AEABarco::StaticClass(), FVector(0, 0, 0), 40.f, 190.f);
    Agregar2(AEALancha::StaticClass(), FVector(400, 200, 0), 18.f, 500.f);
    Agregar2(AEALancha::StaticClass(), FVector(-400, 200, 0), 18.f, 520.f);
    Agregar2(AEAMotoAcuatica::StaticClass(), FVector(200, 500, 0), 12.f, 640.f);
    Agregar2(AEAMotoAcuatica::StaticClass(), FVector(-200, -500, 0), 12.f, 680.f);
    Agregar2(AETBlindado::StaticClass(), FVector(800, 800, 0), 28.f, 370.f);
    Agregar2(AEADron::StaticClass(), FVector(-800, -800, 250), 12.f, 510.f);

    UE_LOG(LogTemp, Log,
        TEXT("GameMode: Rosters por defecto → C1=%d, C2=%d unidades."),
        RosterCuadrilla1.Num(), RosterCuadrilla2.Num());
}