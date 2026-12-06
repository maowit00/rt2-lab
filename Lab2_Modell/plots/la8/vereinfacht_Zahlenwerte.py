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

# %% Rechnen

K_I = K_Rn * T / T_Nn

print(f"K_I = K_Rn * T / T_Nn = {K_I:.4g}")

K_I_hat = math.floor(K_I * 2**RPM_NI) * 2**(-RPM_NI)

print(f"{K_I_hat = :.4g}")

# %% Fehler

abs_Fehler = abs(K_I - K_I_hat)

print(f"Absoluter Fehler: |K_I - K_I_hat| {abs_Fehler :.4g}")

print(f"Relativer Fehler: {abs_Fehler / K_I * 100 = :.4g} %")

# %% Maximaler Regelfehler

INT_MAX = 2**(INT_BITS - 1) - 1

# I-Anteil
KI_int = math.floor(K_I * 2**RPM_NI)

I_max = INT_MAX // KI_int

print(f"Maximaler Fehler I-Anteil: {I_max:,} rpm")

# P-Anteil
KP_int = math.floor(K_Rn * 2**RPM_NN)

P_max = INT_MAX // KP_int

print(f"Maximaler Fehler P-Anteil: {P_max:,} rpm")

# Gemeinsamer maximaler Fehler
PI_max = min(I_max, P_max)

print(f"Maximaler Fehler P + I:    {PI_max:,} rpm")

# %%
