function wyn = porownaj_tb(uno_f, nowy_f, uno_r, nowy_r)
% Porownuje wyjscia regulatora z uno.slx (krok 2^-13) z nowym regulatorem (krok 2^-10).
% Wejscia: timeseries (TB_f i TB_r z uno oraz tb_f_new i tb_r_new z nowego modelu).
% Przyklad: wyn = porownaj_tb(out.TB_f, tb_f_new, out.TB_r, tb_r_new);

    wyn.front = porownaj_jeden(uno_f, nowy_f, 'TB_f (przod)');
    wyn.rear  = porownaj_jeden(uno_r, nowy_r, 'TB_r (tyl)');

    fprintf('\n--- Podsumowanie ---\n');
    fprintf('TB_f: max |roznica| = %.4g N*m, RMS = %.4g, przesuniecie = %d prob.\n', ...
        wyn.front.maxAbs, wyn.front.rms, wyn.front.lag);
    fprintf('TB_r: max |roznica| = %.4g N*m, RMS = %.4g, przesuniecie = %d prob.\n', ...
        wyn.rear.maxAbs, wyn.rear.rms, wyn.rear.lag);
end

function r = porownaj_jeden(a, b, etykieta)
    ta = a.Time(:);
    tb = b.Time(:);
    tmax = min(ta(end), tb(end));
    t = tb(tb <= tmax);

    a2 = resample(a, t, 'zoh');
    da = double(squeeze(a2.Data));
    db = double(squeeze(b.Data));
    db = db(1:numel(t));
    da = da(:);
    db = db(:);

    d0 = da - db;

    lagi = -3:3;
    bledy = zeros(size(lagi));
    for k = 1:numel(lagi)
        bledy(k) = max(abs(przesun(da, db, lagi(k))));
    end
    [~, idx] = min(bledy);
    lag = lagi(idx);

    r.t = t;
    r.diff = d0;
    r.maxAbs = max(abs(d0));
    r.rms = sqrt(mean(d0.^2));
    r.lag = lag;
    r.maxAbsPoPrzesunieciu = bledy(idx);

    figure('Name', etykieta);
    subplot(2,1,1);
    plot(t, da, 'LineWidth', 1.2); hold on;
    plot(t, db, '--', 'LineWidth', 1.2); grid on;
    legend('uno', 'nowy regulator');
    ylabel('moment [N m]');
    title(etykieta);
    subplot(2,1,2);
    plot(t, d0); grid on;
    xlabel('t [s]');
    ylabel('roznica [N m]');
    title(sprintf('max |roznica| = %.3g', r.maxAbs));
end

function d = przesun(a, b, lag)
    if lag > 0
        d = a(1+lag:end) - b(1:end-lag);
    elseif lag < 0
        d = a(1:end+lag) - b(1-lag:end);
    else
        d = a - b;
    end
end
