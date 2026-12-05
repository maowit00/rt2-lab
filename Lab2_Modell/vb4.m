% Laborversuch Regelungstechnik / Systemtechnik 2:
%   Motorboard - Teil 2
% WS26-27

% Vorbereitungsaufgabe 4: Stick-Slip-Effekt

%% -------------- Reset WorkSpace ---------------

clear;
close all;
clc;

slCharacterEncoding('UTF-8')

%% Setup

% Plots Output Directory 
plots_directory = 'plots/vb4/';

if ~exist(plots_directory, 'dir')
  mkdir(plots_directory);
end

% Plots Font Setup

PLOT_LINE_WIDTH = 2;
TITLE_FONT_SIZE = 24;
LABEL_FONT_SIZE = 16;

%% ------------- Batch Simulation ---------------

run('params_m.m');

% Overwrite for the next Simulation
friction_offset = 0.01;

model = 'Regelkreis_ZK';

fetch_block = @(name) [model, '/' name];

load_system(model);

%% ------------- Position Sprungantwort ---------

SimInput = Simulink.SimulationInput(model);

Sollposition_Block = fetch_block('Step1');

SimInput = SimInput.setBlockParameter(Sollposition_Block, 'Before', '0');
SimInput = SimInput.setBlockParameter(Sollposition_Block, 'After', '10');

SimInput = SimInput.setBlockParameter(fetch_block('Manual Switch1'), 'sw', '0');
SimInput = SimInput.setBlockParameter(fetch_block('Manual Switch'), 'sw', '0');
SimInput = SimInput.setBlockParameter(fetch_block('Manual Switch5'), 'sw', '0');

SimOutput = sim(SimInput);

t = SimOutput.t;
n = SimOutput.n;
phi = SimOutput.phi;

% ------ Drehzahl Plot ------

fig = figure();

plot(t, n, 'r','LineWidth', PLOT_LINE_WIDTH);

ylabel('Drehzahl [U/min]', 'FontSize', LABEL_FONT_SIZE);
xlabel('Zeit [sec]', 'FontSize', LABEL_FONT_SIZE);

title('Stick-Slip-Effekt Sprungantwort Positionregelung', 'FontSize', TITLE_FONT_SIZE);

exportgraphics(fig, ...
  [plots_directory, 'Sprungantwort_Positionregelung_n.svg'], ...
  ContentType='vector');

% ------ Position Plot ------

fig = figure();

plot(t, phi, 'b','LineWidth', PLOT_LINE_WIDTH);

ylabel('Position [U]', 'FontSize', LABEL_FONT_SIZE);
xlabel('Zeit [sec]', 'FontSize', LABEL_FONT_SIZE);

title('Stick-Slip-Effekt Sprungantwort Positionregelung', 'FontSize', TITLE_FONT_SIZE);

exportgraphics(fig, ...
  [plots_directory, 'Sprungantwort_Positionregelung_phi.svg'], ...
  ContentType='vector');

