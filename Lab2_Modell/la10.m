% Laborversuch Regelungstechnik / Systemtechnik 2:
%   Motorboard - Teil 2
% WS26-27

% Laboraufgabe 10:
%  Verifikation der Integer-Realisierungen der Regler
%  in Simulink

%% -------------- Reset WorkSpace ---------------

clear;
close all;
clc;

slCharacterEncoding('UTF-8')

%% Setup

% Plots Output Directory 
plots_directory = 'plots/la10/';

if ~exist(plots_directory, 'dir')
  mkdir(plots_directory);
end

% Plots Font Setup

PLOT_LINE_WIDTH = 2;
TITLE_FONT_SIZE = 24;
LABEL_FONT_SIZE = 16;

%% ------------- Fresh Compile ---------------

mex zP_pos_int.c

mex zPIawu_n_int.c

%% ------------- Batch Simulation ---------------

run('params_m.m');

model = 'Regelkreis_ZD_C_int';

fetch_block = @(name) [model, '/' name];

load_system(model);

%% ------------- Drehzahl Sprungantwort ---------

SimInput = Simulink.SimulationInput(model);

Solldrehzahl_Block = fetch_block('Step');

SimInput = SimInput.setBlockParameter( ...
  Solldrehzahl_Block, 'Before', '1000');
SimInput = SimInput.setBlockParameter( ...
  Solldrehzahl_Block, 'After', '3000');

SimInput = SimInput.setBlockParameter( ...
  fetch_block('Manual Switch1'), 'sw', '0');
SimInput = SimInput.setBlockParameter( ...
  fetch_block('Manual Switch'), 'sw', '1');

SimOutput = sim(SimInput);

t = SimOutput.t;
n = SimOutput.n;
phi = SimOutput.phi;

% ------ Drehzahl Plot ------

fig = figure();

plot(t, n, 'r', ...
  'LineWidth', PLOT_LINE_WIDTH);

xlim([0.9, 1.3]);
ylim([800, 3200]);

ylabel('Drehzahl [U/min]', ...
  'FontSize', LABEL_FONT_SIZE);
xlabel('Zeit [sec]', ...
  'FontSize', LABEL_FONT_SIZE);

title('Sprungantwort Drehzahlregelung', ...
  'FontSize', TITLE_FONT_SIZE);

exportgraphics(fig, ...
  [plots_directory, 'Sprungantwort_Drehzahlregelung_n.svg'], ...
  ContentType='vector');

% ------ Position Plot ------

fig = figure();

plot(t, phi, 'b', ...
  'LineWidth', PLOT_LINE_WIDTH);

xlim([0.9, 1.3]);

ylabel('Position [U]', ...
  'FontSize', LABEL_FONT_SIZE);
xlabel('Zeit [sec]', ...
  'FontSize', LABEL_FONT_SIZE);

title('Sprungantwort Drehzahlregelung', ...
  'FontSize', TITLE_FONT_SIZE);

exportgraphics(fig, ...
  [plots_directory, 'Sprungantwort_Drehzahlregelung_phi.svg'], ...
  ContentType='vector');

%% ------------- Position Sprungantwort ---------

SimInput = Simulink.SimulationInput(model);

Sollposition_Block = fetch_block('Step1');

SimInput = SimInput.setBlockParameter( ...
  Sollposition_Block, 'Before'  , '0');
SimInput = SimInput.setBlockParameter( ...
  Sollposition_Block, 'After', '10');

SimInput = SimInput.setBlockParameter( ...
  fetch_block('Manual Switch1'), 'sw', '0');
SimInput = SimInput.setBlockParameter( ...
  fetch_block('Manual Switch'), 'sw', '0');
SimInput = SimInput.setBlockParameter( ...
  fetch_block('Manual Switch5'), 'sw', '0');

SimOutput = sim(SimInput);

t = SimOutput.t;
n = SimOutput.n;
phi = SimOutput.phi;

% ------ Drehzahl Plot ------

fig = figure();

plot(t, n, 'r', ...
  'LineWidth', PLOT_LINE_WIDTH);

xlim([0.9, 1.3]);

ylabel('Drehzahl [U/min]', ...
  'FontSize', LABEL_FONT_SIZE);
xlabel('Zeit [sec]', ...
  'FontSize', LABEL_FONT_SIZE);

title('Sprungantwort Positionregelung', ...
  'FontSize', TITLE_FONT_SIZE);

exportgraphics(fig, ...
  [plots_directory, 'Sprungantwort_Positionregelung_n.svg'], ...
  ContentType='vector');

% ------ Position Plot ------

fig = figure();

plot(t, phi, 'b', ...
  'LineWidth', PLOT_LINE_WIDTH);

xlim([0.9, 1.3]);

ylabel('Position [U]', ...
  'FontSize', LABEL_FONT_SIZE);
xlabel('Zeit [sec]', ...
  'FontSize', LABEL_FONT_SIZE);

title('Sprungantwort Positionregelung', ...
  'FontSize', TITLE_FONT_SIZE);

exportgraphics(fig, ...
  [plots_directory, 'Sprungantwort_Positionregelung_phi.svg'], ...
  ContentType='vector');

