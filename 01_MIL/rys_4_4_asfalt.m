% Rys. 4.4: predkosc, poslizg przedni i momenty hamujace
% Najpierw: uno_data; tryb = 3; out = sim('mil_double_s5');

v = squeeze(out.v.Data);
k = find(v < 0.05 & out.v.Time > 0.1, 1);     % chwila zatrzymania
if isempty(k)
    k = numel(v);
    fprintf('UWAGA: pojazd sie nie zatrzymal. Koniec symulacji: t = %.3f s, v = %.2f m/s\n', out.v.Time(k), v(k));
end
t_stop = out.v.Time(k);
droga  = out.car_distance.Data(end);
fprintf('t = %.3f s, droga = %.2f m\n', t_stop, droga);

figure; try, theme(gcf,'light'); catch, end

subplot(3,1,1)
plot(out.v.Time, squeeze(out.v.Data), 'LineWidth', 1.5)
grid on; xlim([0 t_stop])
ylabel('v [m/s]'); title('Prędkość pojazdu')

subplot(3,1,2)
plot(out.lambda_f.Time, squeeze(out.lambda_f.Data), 'LineWidth', 1.5)
grid on; xlim([0 t_stop]); ylim([0 1.05])
ylabel('\lambda_f [-]'); title('Poślizg osi przedniej')

subplot(3,1,3)
plot(out.TB_f_zac.Time, squeeze(out.TB_f_zac.Data)); hold on
plot(out.TB_r_zac.Time, squeeze(out.TB_r_zac.Data))
grid on; xlim([0 t_stop])
ylabel('T_B [N·m]'); xlabel('t [s]'); title('Momenty hamujące')
legend('przód', 'tył')
