% Rys. 4.5: wspolczynnik tarcia, poslizg tylny i opoznienie
% Najpierw: uno_data; tryb = 3; out = sim('mil_double_s5');

v = squeeze(out.v.Data);
k = find(v < 0.05 & out.v.Time > 0.1, 1);     % chwila zatrzymania
if isempty(k), k = numel(v); end              % brak zatrzymania: caly przebieg
t_stop = out.v.Time(k);

figure; try, theme(gcf,'light'); catch, end

subplot(3,1,1)
plot(out.v_prim.Time, -squeeze(out.v_prim.Data), 'LineWidth', 1.5)
grid on; xlim([0 t_stop])
ylabel('[m/s^2]'); xlabel('t [s]'); title('Opóźnienie pojazdu')


subplot(3,1,3)
plot(out.mu_f.Time, squeeze(out.mu_f.Data), 'LineWidth', 1.5); hold on
plot(out.mu_r.Time, squeeze(out.mu_r.Data))
grid on; xlim([0 t_stop]); ylim([0 1.4])
ylabel('\mu [-]'); title('Współczynnik tarcia')
legend('przód', 'tył', 'Location', 'southeast')

subplot(3,1,2)
plot(out.lambda_r.Time, squeeze(out.lambda_r.Data), 'LineWidth', 1.5)
grid on; xlim([0 t_stop]); ylim([0 1.05])
ylabel('\lambda_r [-]'); title('Poślizg osi tylnej')

