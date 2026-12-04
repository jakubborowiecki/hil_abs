%% HiL (STM32 + FPGA) vs MIL: wielkosci fizyczne i moment tylnej osi
% Wymaga: D:\ABS\05_wyniki\hil_nagranie.mat (z hil_nagranie.m, firmware z TIM2 1024 Hz)
%         D:\ABS\01_1_mil_fpt\wzorzec_double.mat  (pelny MIL, krok 2^-13 s: v, w_f, w_r, lambda, car_distance)
%         D:\ABS\01_1_mil_fpt\wyniki_mil_s5.mat   (MIL S5: TB, krok 2^-10 s)
R = 0.326;                                              % promien kola [m]

H = load('D:\ABS\05_wyniki\hil_nagranie.mat');  hil = H.hil;
O = load('D:\ABS\01_1_mil_fpt\wzorzec_double.mat');  out = O.out;
S = load('D:\ABS\01_1_mil_fpt\wyniki_mil_s5.mat');

n  = numel(hil.v);
th = (0:n-1)' / 1024;                                   % krok regulatora = 2^-10 s
assert(max(abs(hil.t(:) - th)) < 1e-9, 'W nagraniu sa zgubione rekordy - powtorz nagranie');

% MIL co 2^-13 s -> siatka HiL (k/1024 s = 8k probek MIL)
idx = 1:8:8*n;
g = @(ts) reshape(double(squeeze(ts.Data)), [], 1);
sub = @(ts) subsref(g(ts), substruct('()', {idx}));
v_m  = sub(out.v);        wf_m = sub(out.w_f);      wr_m = sub(out.w_r);
lf_m = sub(out.lambda_f); lr_m = sub(out.lambda_r); dist_m = sub(out.car_distance);

v_h = hil.v(:);  wf_h = hil.w_f(:);  wr_h = hil.w_r(:);
lf_h = 1 - wf_h * R ./ max(v_h, 0.5);                   % poslizg liczony z odebranych v, w (jak MIL: 1 - wR/v)
lr_h = 1 - wr_h * R ./ max(v_h, 0.5);

%% 1) wielkosci fizyczne: RMSE wzgledem MIL
fprintf('\n=== 1) Wielkosci fizyczne (HiL vs MIL double, %d probek, %.2f s) ===\n', n, th(end));
nazwa = {'v [m/s]', 'w_f [rad/s]', 'w_r [rad/s]'};
H1 = {v_h, wf_h, wr_h};  M1 = {v_m, wf_m, wr_m};
for i = 1:3
    e = H1{i} - M1{i};
    fprintf('%-12s RMSE = %.4f  (%.3f%% RMS wzorca), max|e| = %.4f\n', nazwa{i}, ...
            sqrt(mean(e.^2)), 100*sqrt(mean(e.^2))/sqrt(mean(M1{i}.^2)), max(abs(e)));
end
% poslizg tylko w fazie hamowania z v > 2 m/s (przy v ~ 0 poslizg nie ma sensu)
hamow = v_m > 2 & v_h > 2;
for i = 1:2
    if i == 1, lh = lf_h; lm = lf_m; nm = 'lambda_f'; else, lh = lr_h; lm = lr_m; nm = 'lambda_r'; end
    e = lh(hamow) - lm(hamow);
    fprintf('%-12s RMSE = %.4f, max|e| = %.4f (tylko v > 2 m/s)\n', nm, sqrt(mean(e.^2)), max(abs(e)));
end
% sredni poslizg w fazie sterowania (po estymacji, przed koncem): t = 1.3 ... 3.3 s
ster = th >= 1.3 & th <= 3.3;
fprintf('sredni lambda_f w fazie sterowania: HiL %.4f, MIL %.4f\n', mean(lf_h(ster)), mean(lf_m(ster)));
fprintf('sredni lambda_r w fazie sterowania: HiL %.4f, MIL %.4f\n', mean(lr_h(ster)), mean(lr_m(ster)));

%% czas i droga zatrzymania (v < 0.05 m/s)
kh = find(v_h < 0.05, 1);   km = find(v_m < 0.05, 1);
dist_h = trapz(th(1:kh), v_h(1:kh));
dist_mil = dist_m(km);
fprintf('\nCzas zatrzymania:  HiL %.4f s, MIL %.4f s, roznica %+.1f ms (%+.2f%%)\n', ...
        th(kh), th(km), 1e3*(th(kh)-th(km)), 100*(th(kh)-th(km))/th(km));
fprintf('Droga zatrzymania: HiL %.2f m, MIL %.2f m, roznica %+.2f m (%+.2f%%)\n', ...
        dist_h, dist_mil, dist_h - dist_mil, 100*(dist_h - dist_mil)/dist_mil);

%% 2) moment tylnej (i przedniej) osi vs MIL S5, z oknami zdarzen dopasowanymi do kazdej osi
fprintf('\n=== 2) Moment hamujacy: HiL vs MIL S5 (krok 2^-10 s) ===\n');
m = min(n, numel(S.tb_f_mil_s5.Data));                  % S5 trwa 4 s
oknaF = [1 8; 48 64; 835 850; 1225 1240; 3570 3592];
oknaR = [1 8; 25 40; 410 425; 830 845; 1225 1240; 3570 3592; 3750 3765];
D = {hil.tb_f(:), S.tb_f_mil_s5, oknaF, 'T_B,f';
     hil.tb_r(:), S.tb_r_mil_s5, oknaR, 'T_B,r'};
for s = 1:2
    tb = D{s,1}(1:m);  bi = reshape(double(squeeze(D{s,2}.Data)), [], 1);  bi = bi(1:m);
    e = tb - bi;
    ok = true(m, 1);  w = D{s,3};  w = w(w(:,2) <= m, :);
    for j = 1:size(w,1), ok(w(j,1):w(j,2)) = false; end
    fprintf('%s: RMSE calosc %.2f N*m (%.2f%% RMS wzorca) | poza oknami %.3f N*m (max %.1f) | w oknach %.1f N*m\n', ...
            D{s,4}, sqrt(mean(e.^2)), 100*sqrt(mean(e.^2))/sqrt(mean(bi.^2)), ...
            sqrt(mean(e(ok).^2)), max(abs(e(ok))), sqrt(mean(e(~ok).^2)));
end

%% wykresy
figure('Name', 'HiL vs MIL: wielkosci fizyczne');
subplot(2,3,1); plot(th, v_m, th, v_h); grid on; ylabel('v [m/s]'); legend('MIL', 'HiL');
subplot(2,3,2); plot(th, wf_m, th, wf_h); grid on; ylabel('\omega_f [rad/s]');
subplot(2,3,3); plot(th(hamow), lf_m(hamow), th(hamow), lf_h(hamow)); grid on; ylabel('\lambda_f [-]');
subplot(2,3,4); plot(th, v_h - v_m); grid on; ylabel('e_v [m/s]'); xlabel('t [s]');
subplot(2,3,5); plot(th, wf_h - wf_m); grid on; ylabel('e_{\omega f} [rad/s]'); xlabel('t [s]');
subplot(2,3,6); plot(th(hamow), lf_h(hamow) - lf_m(hamow)); grid on; ylabel('e_{\lambda f} [-]'); xlabel('t [s]');
