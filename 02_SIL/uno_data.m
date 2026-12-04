%% 
g     = 9.8;    %     m/s²
a     = 1.186;  %     m     (odleglosc od srodka masy, os przednia
b     = 1.258;  %     m     (odleglosc od srodka masy, os tylna
hs    = 0.6;    %     m     (wysokosc masy zawieszonej)
hf    = 0.3;    %     m     (wysokosc masy niezawieszonej przod
hr    = 0.3;    %     m     (wysokosc masy niezawieszonej tyl)
m_tot = 1500;   %     kg
ms    = 1285;   %     kg    masa zawieszona
mf    = 96;     %     kg    masa niezawieszona przod
mr    = 119;    %     kg    masa niezawieszona tyl
Jf    = 1.7;    %     kg*m² moment bezwladnosci przedniego kola
Jr    = 1.7;    %     kg*m² moment bezwladnosci tylniego kola
R     = 0.326;  %     m     promien kola
Tmax  = 8000;   %     N*m   limit momentu hamującego do Saturation


tau = 0.02;        % stala czasowa dla modelu zacisku hamulca
tau_filtr = 0.06;  % stala czasowa do filtra dolnoprzepustowego


v_start = 40;       % poczotkowa predkosc samochodu
w_f_start = v_start/R;   % poczotkowa predkosc katowa przedniego kola
w_r_start = v_start/R;   % poczotkowa predkosc katowa tylnego kola


eta_smc = 15; % współczynnik zbieżności regulatora SMC
% określa jak szybko/agresywnie koryguje blad poslizgu, gdy jest daleko od celu

phi_smc = 0.2; % zakres strefy złagodzenia (boundary layer) wokół celu
% ponizej tego progu regulator przechodzi z ostrego sgn() na lagodna proporcjonalna korekcje


% wspolczynniki nawierzchni suchy asfalt
C1 = 1.2801;
C2 = 23.99;
C3 = 0.52;

% suchy beton
% C1 = 1.1973;
% C2 = 25.168;
% C3 = 0.5373;


% mokry asfalt
% C1 = 0.857;
% C2 = 33.822;
% C3 = 0.347;

%snieg
% C1 = 0.1946;
% C2 = 94.129;
% C3 = 0.0646;



%lod
% C1 = 0.05;
% C2 = 306.39;
% C3 = 0.0646;


% LUT
% LUT
lambda_grid = 0:2^-10:1;                              % 1025 punktów, krok dokładnie 2^-10
mu_table    = C1*(1-exp(-C2*lambda_grid)) - C3*lambda_grid;

m1 = b * m_tot / (a+b);   % czesc masy na przedniej osi
m2 = a * m_tot / (a+b);   % czesc masy na tylnej osi
m3 = (mf * hf + ms * hs + mr * hr) / (a+b); % wspolczynnik transferu masy: okresla ile kg efektywnie przesuwa sie
% między osiami na jednostkę opóźnienia, zalezny od wysokosci,
% srodków mas (hs, hf, hr) i rozstawu osi (a+b)

v_safe_sw = 1.5;   % predkosc po ktorej wylacza sie abs i zaczyna dzialac regulator P
v_safe = 0.5;   % zabezpieczenie aby nie dzielic przez 0
Kp_low = 700;   % regulator P, awaryjne hamowanie

regulator_on = 1; % 1-praca z regulator, 0 - praca bez regulatora

% chattering — szybkie, geste oscylacje sygnału sterującego (momentu hamujacego)
% wokol wartosci docelowej, powstajace przez ostre przelaczanie regulatora (sgn())
% zamiast plynnej korekcji, objawia się "piloksztaltnymi" skokami zamiast gladkiego przebiegu

invTwoJf = 1/(2*Jf);
invTwoJr = 1/(2*Jr);

sample_time = 2^-13;
sample_time_reg = 2^-10;

% filtr wygladzajacy mu_f w regulatorze (krok = sample_time)
Gr = c2d(tf(1,[tau_filtr 1]), sample_time_reg, 'zoh');
num_filtr_reg = Gr.Numerator{1};      % [0 b]
den_filtr_reg = Gr.Denominator{1};    % [1 -a]


% filtr regulatora dla kroku regulatora (S5: sample_time_reg)
Gr_Ts = c2d(tf(1,[tau_filtr 1]), sample_time_reg, 'zoh');
num_filtr_reg_Ts = Gr_Ts.Numerator{1};
den_filtr_reg_Ts = Gr_Ts.Denominator{1};
