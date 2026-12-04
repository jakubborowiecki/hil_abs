%% Scenariusze hamowania: 1 = step, 2 = PWM, 3 = regulator (na jednym wykresie)
clc; clearvars W out

%% ===== USTAWIENIA =====
NAWIERZCHNIA = 4;        % 1 suchy asfalt, 2 mokry asfalt, 3 suchy beton, 4 mokra kostka,
                         % 5 sucha kostka, 6 snieg, 7 lod
MODEL    = 'mil_fpt_s5';
ZMIENNA  = 'tryb';       % nazwa Twojej zmiennej w Simulinku: 1 = step, 2 = PWM, 3 = regulator
FOLDER   = 'D:\ABS\01_1_mil_fpt';
WYNIKI   = 'D:\ABS\01_1_mil_fpt';
ZAPIS    = false;         % zapis .mat i wykresu do WYNIKI

TB_amp   = 8000;         % [N*m] amplituda step i PWM  (uzyj w blokach)
pwm_T    = 1;            % [s]   okres PWM             (Pulse Generator: Period)
pwm_duty = 50;           % [%]   wypelnienie PWM       (Pulse Generator: Pulse Width)
Tmin     = 4;            % minimalny czas symulacji [s]
OBIEKT_DOUBLE = true;    % true = obiekt (model_fpga) w double, bez przepelnien stalego przecinka
V_MIN_LAMBDA  = 1;       % [m/s] poslizg lambda ukrywany (NaN) przy v ponizej tej wartosci; 0 = nie ukrywaj

%% ===== NAWIERZCHNIE (Bhandari et al. 2012, Tabela 1) =====
tab_C = [ 1.2801 23.99   0.5200;  0.8570 33.822 0.3470;  1.1973 25.168 0.5373;
          0.4004 33.708  0.1204;  1.3713 6.4565  0.6691;  0.1946 94.129 0.0646;
          0.0500 306.39  0.0000 ];
nazwy = {'suchy asfalt','mokry asfalt','suchy beton','mokra kostka','sucha kostka','snieg','lod'};

%% ===== PRZYGOTOWANIE =====
cd(FOLDER); uno_data;                               % parametry pojazdu i regulatora (R, g, v_start...)
C1 = tab_C(NAWIERZCHNIA,1); C2 = tab_C(NAWIERZCHNIA,2); C3 = tab_C(NAWIERZCHNIA,3);
mu_table = C1*(1-exp(-C2*lambda_grid)) - C3*lambda_grid;
mu_ref   = max(mu_table);
Tsim     = max(Tmin, 1.5*v_start/(mu_ref*g) + 1);
fprintf('Nawierzchnia: %s | mu_max = %.3f | czas symulacji %.1f s\n', nazwy{NAWIERZCHNIA}, mu_ref, Tsim);

load_system(MODEL); T_old = get_param(MODEL,'StopTime');
set_param(MODEL,'StopTime',num2str(Tsim));

PLANT   = [MODEL '/model_fpga'];                    % obiekt: pojazd + opona
dto_old = get_param(PLANT,'DataTypeOverride');
dta_old = get_param(PLANT,'DataTypeOverrideAppliesTo');
if OBIEKT_DOUBLE
    set_param(PLANT,'DataTypeOverride','Double');
    set_param(PLANT,'DataTypeOverrideAppliesTo','AllNumericTypes');
end

etyk ={'1: step','2: Sygnal protoskotny','3: regulator'};
kol  = [0.00 0.45 0.74; 0.85 0.33 0.10; 0.47 0.67 0.19];

%% ===== SYMULACJE =====
for m = 1:3
    assignin('base', ZMIENNA, m);                   % przelacza wejscie w Simulinku
    fprintf('Symulacja %s ... ', etyk{m});
    try
        out = sim(MODEL);
    catch ME                                        % przy bledzie przywroc model i przerwij
        set_param(MODEL,'StopTime',T_old);
        set_param(PLANT,'DataTypeOverride',dto_old);
        set_param(PLANT,'DataTypeOverrideAppliesTo',dta_old);
        rethrow(ME);
    end

    [tv,v]   = sig(out, {'v','v_car'});
    [ta,acc] = sig(out, {'v_prim','car_acceleration'});   % uwaga: nie 'a' (to parametr z uno_data)
    [twf,wf] = sig(out, {'w_f'});      [twr,wr] = sig(out, {'w_r'});
    [tlf,lf] = sig(out, {'lambda_f'}); [tlr,lr] = sig(out, {'lambda_r'});
    % moment podawany do obiektu (wyjscie przelacznika: step / PWM / regulator)
    [tbf,bf] = sig(out, {'TB_f_zad'});             [tbr,br] = sig(out, {'TB_r_zad'});
    [tmf,muf] = sig(out, {'mu_f'});    [tmr,mur] = sig(out, {'mu_r'});
    try, [td,d] = sig(out, {'car_distance'}); catch, td = tv; d = cumtrapz(tv, v); end

    i0 = find(v <= 0.05, 1); if isempty(i0), i0 = numel(v); end
    ts = tv(i0);                                    % czas zatrzymania

    W(m).tv  = tv(tv<=ts);    W(m).v  = v(tv<=ts);
    W(m).ta  = ta(ta<=ts);    W(m).a  = acc(ta<=ts);
    W(m).td  = td(td<=ts);    W(m).d  = d(td<=ts);
    W(m).twf = twf(twf<=ts);  W(m).wf = wf(twf<=ts);
    W(m).twr = twr(twr<=ts);  W(m).wr = wr(twr<=ts);
    W(m).tlf = tlf(tlf<=ts);  W(m).lf = lf(tlf<=ts);
    W(m).tlr = tlr(tlr<=ts);  W(m).lr = lr(tlr<=ts);
    W(m).tbf = tbf(tbf<=ts);  W(m).bf = bf(tbf<=ts);
    W(m).tbr = tbr(tbr<=ts);  W(m).br = br(tbr<=ts);
    W(m).tmf = tmf(tmf<=ts);  W(m).muf = muf(tmf<=ts);
    W(m).tmr = tmr(tmr<=ts);  W(m).mur = mur(tmr<=ts);

    % lambda = 1 - w*R/v nie ma sensu przy v -> 0: ukryj ponizej V_MIN_LAMBDA
    W(m).lf(interp1(tv, v, W(m).tlf, 'previous', 'extrap') < V_MIN_LAMBDA) = NaN;
    W(m).lr(interp1(tv, v, W(m).tlr, 'previous', 'extrap') < V_MIN_LAMBDA) = NaN;
    W(m).t_stop = ts;
    W(m).droga  = interp1(td, d, ts, 'previous', 'extrap');
    W(m).a_sr   = v_start/ts;
    W(m).a_max  = min(W(m).a);
    fprintf('t_stop = %.3f s, droga = %.2f m\n', ts, W(m).droga);
    if m == 2                                       % diagnostyka PWM: rozpedzanie kola po zwolnieniu hamulca
        % for tq = [0.52 0.56 0.6 0.7 0.9]
        %     fprintf('   t=%.2f v=%.1f wf=%.1f lf=%.3f muf=%.3f TB_f=%.0f\n', tq, ...
        %         interp1(tv,v,tq), interp1(twf,wf,tq), interp1(tlf,lf,tq), interp1(tmf,muf,tq), interp1(tbf,bf,tq));
        % end
    end
    [lmin, im] = min(lf);                           % diagnostyka: gdzie lambda_f jest najnizsza (przed ukrywaniem)
    fprintf('   min lambda_f = %.2f przy t = %.3f s, v = %.2f m/s\n', ...
        lmin, tlf(im), interp1(tv, v, tlf(im), 'previous', 'extrap'));
end
set_param(MODEL,'StopTime',T_old);                  % przywroc (modelu nie zapisuj)
set_param(PLANT,'DataTypeOverride',dto_old);
set_param(PLANT,'DataTypeOverrideAppliesTo',dta_old);

%% ===== WYKRES =====
fig = figure('Color','w','Position',[40 40 1500 950]); try, theme(fig,'light'); catch, end
tl = tiledlayout(4,3,'TileSpacing','compact','Padding','compact');
title(tl, sprintf('Hamowanie: %s, v_0 = %.0f m/s', nazwy{NAWIERZCHNIA}, v_start));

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
    if isempty(opis{k,1}), continue, end                   % pusty kafel
    nexttile(k);
    if strcmp(opis{k,1}, 'PODSUMOWANIE')                   % panel z podsumowaniem
        axis off
        txt = {'\bfPodsumowanie'};
        for m = 1:3
            txt{end+1} = sprintf('%s: t = %.2f s, droga = %.1f m, a_{śr} = %.1f m/s²', ...
                etyk{m}, W(m).t_stop, W(m).droga, W(m).a_sr);
        end
        text(0, 0.9, txt, 'VerticalAlignment','top','FontSize',10);
        continue
    end
    hold on; grid on
    for m = 1:3
        plot(W(m).(opis{k,3}), W(m).(opis{k,4}), 'Color',kol(m,:), 'LineWidth',1.5);
    end
    title(opis{k,1}, 'FontSize',10);
    ylabel(opis{k,2});
    if k == 7 || k == 8, ylim([-0.1 1.1]); end
    if k >= 10, xlabel('t [s]'); end
    legend(etyk, 'Location','best', 'FontSize',8);
end

if ZAPIS
    plik = sprintf('scenariusze_%s', strrep(nazwy{NAWIERZCHNIA},' ','_'));
    save(fullfile(WYNIKI,[plik '.mat']), 'W','NAWIERZCHNIA','nazwy','tab_C');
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