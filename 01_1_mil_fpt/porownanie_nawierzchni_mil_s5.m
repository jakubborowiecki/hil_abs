%% Porownanie nawierzchni: ten sam regulator, rozne nawierzchnie na jednym wykresie
clc; clearvars W out

%% ===== USTAWIENIA =====
LISTA    = [6 7];      % nawierzchnie do porownania (numery z tabeli ponizej, dowolna liczba)
                         % 1 suchy asfalt, 2 mokry asfalt, 3 suchy beton, 4 mokra kostka,
                         % 5 sucha kostka, 6 snieg, 7 lod
MODEL    = 'mil_double_s5';
ZMIENNA  = 'tryb';       % przelacznik wejscia w Simulinku
TRYB     = 3;            % 3 = regulator
FOLDER   = 'D:\ABS\01_MIL';
WYNIKI   = 'D:\ABS\05_wyniki';
ZAPIS    = false;        % zapis .mat i wykresu do WYNIKI

OBIEKT_DOUBLE = false;   % false = obiekt stalopozycyjny (zwalidowany: suchy asfalt, mokry asfalt, beton, snieg)
                         % true  = obiekt w double (np. dla kostki i lodu, gdzie stale przecinek sie przepelnia)
V_MIN_LAMBDA  = 0;       % [m/s] poslizg lambda ukrywany (NaN) przy v ponizej tej wartosci; 0 = nie ukrywaj
Tmin = 4;                % minimalny czas symulacji [s]
Tmax = 40;               % maksymalny czas symulacji [s] (snieg hamuje ok. 20 s)

%% ===== NAWIERZCHNIE (Bhandari et al. 2012, Tabela 1) =====
tab_C = [ 1.2801 23.99   0.5200;  0.8570 33.822 0.3470;  1.1973 25.168 0.5373;
          0.4004 33.708  0.1204;  1.3713 6.4565  0.6691;  0.1946 94.129 0.0646;
          0.0500 306.39  0.0000 ];
nazwy = {'suchy asfalt','mokry asfalt','suchy beton','mokra kostka','sucha kostka','snieg','lod'};

%% ===== PRZYGOTOWANIE =====
cd(FOLDER); uno_data;                               % parametry pojazdu i regulatora (R, g, v_start...)
load_system(MODEL); T_old = get_param(MODEL,'StopTime');
PLANT   = [MODEL '/model_fpga'];
dto_old = get_param(PLANT,'DataTypeOverride');
dta_old = get_param(PLANT,'DataTypeOverrideAppliesTo');
if OBIEKT_DOUBLE
    set_param(PLANT,'DataTypeOverride','Double');
    set_param(PLANT,'DataTypeOverrideAppliesTo','AllNumericTypes');
end
assignin('base', ZMIENNA, TRYB);

etyk = nazwy(LISTA);
% paleta czytelna na bialym tle (bez zoltego): niebieski, pomaranczowo-czerwony, zielony, fioletowy, bordowy, turkusowy, czarny
pal = [0.00 0.45 0.74;  0.85 0.33 0.10;  0.20 0.60 0.20;  0.49 0.18 0.56;  0.64 0.08 0.18;  0.00 0.55 0.55;  0.10 0.10 0.10];
kol = pal(mod((1:numel(LISTA))-1, size(pal,1)) + 1, :);

%% ===== SYMULACJE =====
for s = 1:numel(LISTA)
    p  = LISTA(s);
    C1 = tab_C(p,1); C2 = tab_C(p,2); C3 = tab_C(p,3);
    mu_table = C1*(1-exp(-C2*lambda_grid)) - C3*lambda_grid;   % model czyta to z workspace
    mu_ref   = max(mu_table);
    if C3 > 0, lam_opt = log(C1*C2/C3)/C2; else, lam_opt = NaN; end
    Tsim = min(Tmax, max(Tmin, 1.5*v_start/(mu_ref*g) + 1));
    set_param(MODEL,'StopTime',num2str(Tsim));
    fprintf('Nawierzchnia %-13s | mu_max = %.3f | lambda_opt = %.3f | symulacja %.1f s ... ', ...
        nazwy{p}, mu_ref, lam_opt, Tsim);

    try
        out = sim(MODEL);
    catch ME
        przywroc(MODEL, T_old, PLANT, dto_old, dta_old);
        rethrow(ME);
    end

    [tv,v]   = sig(out, {'v','v_car'});
    [ta,acc] = sig(out, {'v_prim','car_acceleration'});   % uwaga: nie 'a' (to parametr z uno_data)
    [twf,wf] = sig(out, {'w_f'});      [twr,wr] = sig(out, {'w_r'});
    [tlf,lf] = sig(out, {'lambda_f'}); [tlr,lr] = sig(out, {'lambda_r'});
    [tbf,bf] = sig(out, {'TB_f_zad'}); [tbr,br] = sig(out, {'TB_r_zad'});
    [tmf,muf] = sig(out, {'mu_f'});    [tmr,mur] = sig(out, {'mu_r'});
    try, [td,d] = sig(out, {'car_distance'}); catch, td = tv; d = cumtrapz(tv, v); end

    i0 = find(v <= 0.05, 1); zatrzymany = ~isempty(i0);
    if ~zatrzymany, i0 = numel(v); end
    ts = tv(i0);                                    % czas zatrzymania (lub koniec symulacji)

    % srednia lambda_f w fazie sterowania (od 1,5 s do 0,5 s przed zatrzymaniem), przed ukrywaniem
    ok = tlf >= 1.5 & tlf <= ts-0.5;  lf_sr = mean(lf(ok), 'omitnan');

    W(s).tv  = tv(tv<=ts);    W(s).v  = v(tv<=ts);
    W(s).ta  = ta(ta<=ts);    W(s).a  = acc(ta<=ts);
    W(s).td  = td(td<=ts);    W(s).d  = d(td<=ts);
    W(s).twf = twf(twf<=ts);  W(s).wf = wf(twf<=ts);
    W(s).twr = twr(twr<=ts);  W(s).wr = wr(twr<=ts);
    W(s).tlf = tlf(tlf<=ts);  W(s).lf = lf(tlf<=ts);
    W(s).tlr = tlr(tlr<=ts);  W(s).lr = lr(tlr<=ts);
    W(s).tbf = tbf(tbf<=ts);  W(s).bf = bf(tbf<=ts);
    W(s).tbr = tbr(tbr<=ts);  W(s).br = br(tbr<=ts);
    W(s).tmf = tmf(tmf<=ts);  W(s).muf = muf(tmf<=ts);
    W(s).tmr = tmr(tmr<=ts);  W(s).mur = mur(tmr<=ts);

    % lambda = 1 - w*R/v nie ma sensu przy v -> 0: ukryj ponizej V_MIN_LAMBDA
    W(s).lf(interp1(tv, v, W(s).tlf, 'previous', 'extrap') < V_MIN_LAMBDA) = NaN;
    W(s).lr(interp1(tv, v, W(s).tlr, 'previous', 'extrap') < V_MIN_LAMBDA) = NaN;

    W(s).nazwa = nazwy{p};  W(s).mu_max = mu_ref;  W(s).lam_opt = lam_opt;  W(s).lam_sr = lf_sr;
    W(s).t_stop = ts;       W(s).zatrzymany = zatrzymany;
    W(s).droga  = interp1(td, d, ts, 'previous', 'extrap');
    W(s).a_sr   = v_start/ts;
    if zatrzymany, fprintf('t_stop = %.3f s, droga = %.2f m\n', ts, W(s).droga);
    else,          fprintf('NIE ZATRZYMAL SIE w %.1f s (v = %.1f m/s), droga = %.1f m\n', ts, v(end), W(s).droga); end
end
przywroc(MODEL, T_old, PLANT, dto_old, dta_old);    % modelu nie zapisuj

%% ===== TABELA W KONSOLI =====
fprintf('\n%-14s %8s %9s %9s %10s %9s %9s\n', 'nawierzchnia','mu_max','t [s]','droga [m]','a_sr [m/s2]','lam_opt','lam_f sr');
for s = 1:numel(W)
    fprintf('%-14s %8.3f %9.2f %9.1f %10.2f %9.3f %9.3f\n', W(s).nazwa, W(s).mu_max, W(s).t_stop, ...
        W(s).droga, W(s).a_sr, W(s).lam_opt, W(s).lam_sr);
end

%% ===== WYKRES =====
fig = figure('Color','w','Position',[40 40 1500 950]); try, theme(fig,'light'); catch, end
tl = tiledlayout(4,3,'TileSpacing','compact','Padding','compact');
title(tl, sprintf('Regulator ABS: porownanie nawierzchni, v_0 = %.0f m/s', v_start));

% {tytul, podpis osi Y, pole czasu, pole sygnalu}
opis = { ...
 'Prędkość pojazdu',               'm/s',     'tv', 'v';
 'Przyspieszenie pojazdu',         'm/s²',    'ta', 'a';
 'Droga hamowania',                'm',       'td', 'd';
 'Prędkość kątowa koła przedniego','rad/s',   'twf','wf';
 'Prędkość kątowa koła tylnego',   'rad/s',   'twr','wr';
 'PODSUMOWANIE',                    [],        [],   [];                % kafel 6: podsumowanie
 'Poślizg koła przedniego λ',      '-',       'tlf','lf';
 'Poślizg koła tylnego λ',         '-',       'tlr','lr';
 'Współczynnik tarcia μ, przód',    '-',       'tmf','muf';
 'Moment hamulcowy, przód',        'N·m',     'tbf','bf';
 'Moment hamulcowy, tył',          'N·m',     'tbr','br';
 'Współczynnik tarcia μ, tył',     '-',       'tmr','mur'};

for k = 1:size(opis,1)
    nexttile(k);
    if strcmp(opis{k,1}, 'PODSUMOWANIE')
        axis off
        txt = {'\bfPodsumowanie'};
        for s = 1:numel(W)
            txt{end+1} = sprintf('{\\color[rgb]{%.2f %.2f %.2f}\\bf%s}: t = %.2f s, droga = %.1f m, a_{śr} = %.1f m/s²', ...
                kol(s,1), kol(s,2), kol(s,3), W(s).nazwa, W(s).t_stop, W(s).droga, W(s).a_sr);
            txt{end+1} = sprintf('     μ_{max} = %.2f, λ_{opt} = %.2f, λ_f (śr.) = %.2f', W(s).mu_max, W(s).lam_opt, W(s).lam_sr);
        end
        text(0, 0.95, txt, 'VerticalAlignment','top','FontSize',9);
        continue
    end
    hold on; grid on
    for s = 1:numel(W)
        plot(W(s).(opis{k,3}), W(s).(opis{k,4}), 'Color',kol(s,:), 'LineWidth',1.5);
    end
    title(opis{k,1}, 'FontSize',10);
    ylabel(opis{k,2});
    if k == 7 || k == 8, ylim([-0.1 1.1]); end
    if k >= 10, xlabel('t [s]'); end
    legend(etyk, 'Location','best', 'FontSize',8);
end

if ZAPIS
    plik = ['nawierzchnie_' strjoin(strrep(etyk,' ','_'), '_')];
    save(fullfile(WYNIKI,[plik '.mat']), 'W','LISTA','nazwy','tab_C');
    exportgraphics(fig, fullfile(WYNIKI,[plik '.png']), 'Resolution',200, 'BackgroundColor','white');
end

%% ===== FUNKCJE POMOCNICZE =====
function [t,y] = sig(out, kandydaci)
for k = 1:numel(kandydaci)
    try
        s = out.(kandydaci{k}); t = s.Time(:); y = double(squeeze(s.Data(:))); return
    catch
    end
end
error('Brak sygnalu w out: %s', strjoin(kandydaci, ' / '));
end

function przywroc(MODEL, T_old, PLANT, dto_old, dta_old)
set_param(MODEL,'StopTime',T_old);
set_param(PLANT,'DataTypeOverride',dto_old);
set_param(PLANT,'DataTypeOverrideAppliesTo',dta_old);
end
