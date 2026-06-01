// Copyright Epic Games, Inc. All Rights Reserved.
// ============================================================
//  Enemigo.h  –  Clase BASE de toda la jerarquía de enemigos
// ============================================================

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Enemigo.generated.h"

class UStaticMeshComponent;

/**
 * Delegate broadcast cuando este enemigo muere (TimerHandle lo dispara).
 * El GameMode lo escucha para contabilizar bajas de cuadrilla.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEnemigoDead, AEnemigo*, Enemigo);

// ─────────────────────────────────────────────────────────────
//  Enum: identifica a qué cuadrilla pertenece el enemigo
// ─────────────────────────────────────────────────────────────
UENUM(BlueprintType)
enum class ECuadrilla : uint8
{
    Ninguna     UMETA(DisplayName = "Ninguna"),
    Cuadrilla1  UMETA(DisplayName = "Cuadrilla 1"),
    Cuadrilla2  UMETA(DisplayName = "Cuadrilla 2"),
};

// ─────────────────────────────────────────────────────────────
//  AEnemigo  –  Actor base
// ─────────────────────────────────────────────────────────────
UCLASS(Blueprintable, Abstract)
class NAVESUSFX_012026_API AEnemigo : public AActor
{
    GENERATED_BODY()

public:
    AEnemigo();

    // ── Componentes ────────────────────────────────────────
    UPROPERTY(Category = Mesh, VisibleDefaultsOnly, BlueprintReadOnly,
        meta = (AllowPrivateAccess = "true"))
    UStaticMeshComponent* MallaEnemigo;

    // ── Parámetros de movimiento ────────────────────────────
    UPROPERTY(Category = "Enemigo|Movimiento", EditAnywhere, BlueprintReadWrite)
    float VelocidadMovimiento = 600.f;

    UPROPERTY(Category = "Enemigo|Movimiento", EditAnywhere, BlueprintReadWrite)
    float Tolerancia = 80.f;

    UPROPERTY(Category = "Enemigo|Movimiento", EditAnywhere, BlueprintReadWrite)
    FVector LimiteMin = FVector(-2000.f, -2000.f, 0.f);

    UPROPERTY(Category = "Enemigo|Movimiento", EditAnywhere, BlueprintReadWrite)
    FVector LimiteMax = FVector(2000.f, 2000.f, 0.f);

    UPROPERTY(Category = "Enemigo|Movimiento", EditAnywhere, BlueprintReadWrite)
    int32 NumWaypoints = 8;

    // ── Cuadrilla ───────────────────────────────────────────
    /** A qué cuadrilla pertenece este enemigo (asignado por el GameMode) */
    UPROPERTY(Category = "Enemigo|Cuadrilla", EditAnywhere, BlueprintReadWrite)
    ECuadrilla Cuadrilla = ECuadrilla::Ninguna;

    /**
     * Tiempo de vida (segundos) antes de que el enemigo desaparezca.
     * El TimerHandle_Vida dispara la destrucción al cumplirse.
     */
    UPROPERTY(Category = "Enemigo|Cuadrilla", EditAnywhere, BlueprintReadWrite)
    float TiempoVida = 15.f;

    // ── Evento de muerte ────────────────────────────────────
    UPROPERTY(BlueprintAssignable, Category = "Enemigo|Eventos")
    FOnEnemigoDead OnEnemigoDead;

    // ── Ciclo de vida ───────────────────────────────────────
protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    /** Mata al enemigo de forma controlada (dispara el delegate antes de destruir) */
    UFUNCTION(BlueprintCallable, Category = "Enemigo")
    void MorirControlado();

    FORCEINLINE UStaticMeshComponent* GetMallaEnemigo() const { return MallaEnemigo; }

protected:
    /** Puede sobreescribirse para ajustar la malla en subclases */
    virtual void ConfigurarMalla();

private:
    // ── Navegación por waypoints ────────────────────────────
    TArray<FVector> PuntosRuta;
    int32 IndiceActual = 0;
    void GenerarWaypoints();

    // ── Timer de vida ───────────────────────────────────────
    FTimerHandle TimerHandle_Vida;

    /** Callback que dispara el TimerHandle cuando expira TiempoVida */
    void OnTiempoVidaExpirado();
};