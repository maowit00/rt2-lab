#!/usr/bin/env python3

"""
  RT2 Stuff WS26-27
  Motorboard - Teil 2
    - Laboraufgabe 8: Analyse des I-Anteils des Drehzahlreglers
"""

import math

# %% Constants

K_Rn = 0.075
T = 1e-3
T_Nn = 51.1e-3

RPM_NN = 12
RPM_NI = 17

INT_BITS = 32


# %% Scaling Definition

def scale(k: float, n: int = RPM_NI) -> float:
    """Return the integer-scaled representation of a gain."""
    return math.floor(k * 2**n) / 2**n


def integer_coefficient(k: float, n: int) -> int:
    """Return the integer coefficient before scaling back."""
    return math.floor(k * 2**n)


def scale_error(
    k: float,
    n: int = RPM_NI,
    verbose: bool = False
) -> tuple[float, float, float, float]:
    """
    Calculate the integer gain and its signed,
    absolute and relative approximation errors.

    Returns:
        tuple: (k_hat, signed_error, absolute_error,
                relative_error_percent)
    """

    if k == 0:
        raise ValueError("Gain must not be zero.")

    k_hat: float = scale(k, n)

    signed_error: float = k_hat - k
    absolute_error: float = abs(signed_error)
    relative_error: float = signed_error / k * 100

    if verbose:
        print(f"Scaling exponent:    n = {n}")
        print(f"Integer coefficient: {integer_coefficient(k, n)}")
        print(f"Floating-point gain: {k:.10f}")
        print(f"Integer gain:        {k_hat:.10f}")
        print(f"Signed error:        {signed_error:.6e}")
        print(f"Absolute error:      {absolute_error:.6e}")
        print(f"Relative error:      {relative_error:.4f} %")

    return k_hat, signed_error, absolute_error, relative_error


def max_scaled_value_extension(
    k: float,
    n: int,
    extended: int = INT_BITS,
    verbose: bool = False
) -> int:
    """
    Calculate the maximum permissible absolute input
    for an integer multiplication without overflow.
    """

    coefficient: int = integer_coefficient(k, n)
    int_max: int = 2**(extended - 1) - 1

    if coefficient <= 0:
        raise ValueError("Integer scaling coefficient must be positive.")

    max_error: int = int_max // coefficient

    if verbose:
        print(f"Integer coefficient: {coefficient}")
        print(f"INT_MAX:             {int_max}")
        print(f"Maximum error:       {max_error:,}")

    return max_error


# %% Laboraufgabe 8

print(
f"""
Regler Werte:
    {K_Rn   = }
    {T      = }
    {T_Nn   = }

    {RPM_NN = }
    {RPM_NI = }
    {INT_BITS = }
"""
)

print("\n==========================================")
print("Laboraufgabe 8 - I-Anteil Drehzahlregler")
print("==========================================")


# %% 1. Floating-point integral gain

K_I: float = K_Rn * T / T_Nn

print("\n--- 1. Gleitkomma-Wert kI ---")
print(f"kI = {K_I:.10f}")


# %% 2. Integer integral gain and quantization error

print("\n--- 2. Integer-Wert und Fehler ---")

K_I_hat, signed_error, abs_error, rel_error = scale_error(
    K_I,
    RPM_NI,
    verbose=True
)

KI_integer: int = integer_coefficient(K_I, RPM_NI)


# %% 3. Maximum permissible error: I path

print("\n--- 3. Maximaler Regelfehler I-Anteil ---")

I_max: int = max_scaled_value_extension(
    K_I,
    RPM_NI,
    INT_BITS,
    verbose=True
)

# %% 4. Maximum permissible error: P path

print("\n--- 4. Maximaler Regelfehler P-Anteil ---")

P_max: int = max_scaled_value_extension(
    K_Rn,
    RPM_NN,
    INT_BITS,
    verbose=True
)


# %% 5. Combined P and I limits

print("\n--- 5. Ergebnis P- und I-Anteil zusammen ---")

PI_max: int = min(P_max, I_max)

print(f"P path maximum:       {P_max:,} rpm")
print(f"I path maximum:       {I_max:,} rpm")
print(f"Combined maximum:     {PI_max:,} rpm")


# %% 6. Final summary for lab report

print("\n==========================================")
print("ERGEBNISSE LABORAUFGABE 8")
print("==========================================")

print(f"kI (float):           {K_I:.4g}")
print(f"kI (integer):         {K_I_hat:.4g}")
print(f"Integer coefficient: {KI_integer}")

print(f"Absolute error:       {abs_error:.4g}")
print(f"Relative error:       {abs(rel_error):.4g} %")

print(f"Maximum I error:      {I_max:,} rpm")
print(f"Maximum P error:      {P_max:,} rpm")
print(f"Final maximum error:  {PI_max:,} rpm")

print("==========================================")
