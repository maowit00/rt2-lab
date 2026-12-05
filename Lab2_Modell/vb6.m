% Laborversuch Regelungstechnik / Systemtechnik 2:
%   Motorboard - Teil 2
% WS26-27

% Vorbereitungsaufgabe 6: Wurzelortskurve des P-Positionsregelkreises

%% -------------- Reset WorkSpace ---------------

clear;
close all;
clc;

slCharacterEncoding('UTF-8')

%% Setup

% Plots Output Directory 
plots_directory = 'plots/vb6/';

if ~exist(plots_directory, 'dir')
  mkdir(plots_directory);
end

% Plots Font Setup

PLOT_LINE_WIDTH = 2;
TITLE_FONT_SIZE = 24;
LABEL_FONT_SIZE = 16;

%% -------------- System Definition -------------

Z = [-20];              % Nullstellen
P = [0; -18.5; -120];   % Polstellen
K = 1;                  % Verstärkungsfaktor

G = zpk(Z, P, K);

%% -------------- WOK Plot ----------------------

fig = figure();

h = rlocusplot(G);      % Handle auf das Plot-Objekt (nicht rlocus!)

grid on;

h.Title.String    = 'Wurzelortskurve des Positionsregelkreises mit P-Regler';
h.Title.FontSize  = TITLE_FONT_SIZE;

h.XLabel.String   = 'Realteil';
h.XLabel.FontSize = LABEL_FONT_SIZE;

h.YLabel.String   = 'Imaginärteil';
h.YLabel.FontSize = LABEL_FONT_SIZE;

exportgraphics(fig, ...
  [plots_directory, 'WOK_P-Regler.svg'], ...
  ContentType='vector');

savefig(fig, [plots_directory, 'WOK_P-Regler.fig']);

%% -------------- Bifurkationspunkte ------------

% %% Symbolic Math Toolbox

syms s

K_s = 0;

for j = 1:length(P)
    K_s = K_s + 1 / (s - P(j));
end

for i = 1:length(Z)
    K_s = K_s - 1 / (s - Z(i));
end

bifurcation_roots = double(solve(K_s == 0, s));

K_frac = simplifyFraction(K_s);

[Num, Den] = numden(K_frac);

Num = expand(Num);
Den = expand(Den);

% Koeffizientenvektoren (höchste Potenz zuerst)
Num_coeffs = sym2poly(Num);
Den_coeffs = sym2poly(Den);

%% --------------- Print Results ---------------

diary([plots_directory, 'WOK_Bifurcation.TXT']);

% - -- - -- - -- - --

fprintf('K(s) = \n\t');

disp(K_s);

fprintf('K(s) = Num / Den\n\n');

fprintf('Zähler:\n\n');
pretty(Num);

fprintf('\nNenner:\n\n');
pretty(Den);

fprintf('\nNenner faktorisiert:\n\n');
pretty(factor(Den));

disp(vpa(Num, 5));
disp(vpa(Den, 5));

fprintf('Mögliche Bifurkationspunkte:\n\n');

disp(bifurcation_roots);

% - -- - -- - -- - --

diary off;
