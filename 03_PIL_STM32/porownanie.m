% --- dane ---
osie  = {'f','r'};
nazwy = {'MIL','SIL','PIL'};
kol   = {[0 0.45 0.74],[0.85 0.33 0.1],[0.47 0.67 0.19]};
styl  = {'-','--',':'};
szer  = [1.8 1.5 2.2];

figure('Color','w','Position',[100 100 1000 750]);
for k = 1:2
    ax = osie{k};
    s  = {evalin('base',['tb_' ax '_mil_s5']), ...
          evalin('base',['tb_' ax '_sil']), ...
          evalin('base',['tb_' ax '_pil'])};

    % wspolna siatka czasu = czas PIL, ZOH
    t = s{3}.Time(:);
    y = zeros(numel(t),3);
    for i = 1:3
        y(:,i) = interp1(s{i}.Time(:), double(squeeze(s{i}.Data(:))), t, 'previous', 'extrap');
    end

    subplot(2,1,k); hold on; grid on
    for i = 1:3
        plot(t, y(:,i), styl{i}, 'Color', kol{i}, 'LineWidth', szer(i));
    end
    xlabel('t [s]'); ylabel(['TB_' ax ' [N·m]']);
    title(['Moment hamulcowy TB_' ax]); legend(nazwy,'Location','best');

    % --- RMS sygnalow ---
    rmsy = sqrt(mean(y.^2,1));
    % --- RMSE (blad sredniokwadratowy) i MSE ---
    pary = [1 2; 1 3; 2 3];
    fprintf('\n=== TB_%s ===\n', ax);
    for i = 1:3
        fprintf('RMS %s: %.4f\n', nazwy{i}, rmsy(i));
    end
    for p = 1:3
        e = y(:,pary(p,1)) - y(:,pary(p,2));
        fprintf('%s vs %s: MSE = %.4g, RMSE = %.4g, max|e| = %.4g\n', ...
            nazwy{pary(p,1)}, nazwy{pary(p,2)}, mean(e.^2), sqrt(mean(e.^2)), max(abs(e)));
    end
end