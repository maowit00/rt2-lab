% Laborversuch Regelungstechnik / Systemtechnik 2:
%   Motorboard - Teil 2
% WS26-27

% Vorbereitungsaufgabe 3:
%   Überprüfung der Phasenränder der beiden Regler

%% -------------- Reset WorkSpace ---------------

clear;
close all;
clc;

slCharacterEncoding('UTF-8')

%% ---- Auslegung PI-Drehzahl-Regler ----

diary(install_d('../Lab2_Modell/plots/vb3/Drehzahl/DrehzahlRegler_PI_m.TXT'));

run('auslegung_DrehzahlRegler_PI_m');

diary off;

% ---- Save Figures ----

% Plots Output Directory
plots_directory = '../Lab2_Modell/plots/vb3/Drehzahl/';

figs = findall(0, 'Type', 'figure');

for i = 1:numel(figs)

  fig = figs(i);

  filePath = install_d([plots_directory, ...
      sprintf('figure_%02d.svg', fig.Number)]);

  exportgraphics(fig, filePath, 'ContentType', 'vector');
end

%% ---- Auslegung P-Position-Regler ----

clear;
close all;
clc;

slCharacterEncoding('UTF-8')



diary(install_d('../Lab2_Modell/plots/vb3/Position/Positionsregler_P_m.TXT'));

run('auslegung_Positionsregler_P_m');

diary off;

% ---- Save Figures ----

% Plots Output Directory
plots_directory = '../Lab2_Modell/plots/vb3/Position/';

figs = findall(0, 'Type', 'figure');

for i = 1:numel(figs)

  fig = figs(i);

  filePath = install_d([plots_directory, ...
      sprintf('figure_%02d.svg', fig.Number)]);

  exportgraphics(fig, filePath, 'ContentType', 'vector');
end

