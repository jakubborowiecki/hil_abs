function [] = ploting(out)
    %%%%
    figure('units', 'normalized', 'outerposition', [0 0 1 1]);
    subplot(1, 2, 1)
    plot(out.v)
    title("Velocity")
    ylabel("[m/s]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on
    
    subplot(1, 2, 2)
    plot(out.v_prim)
    title("Acceleration")
    ylabel("[m/s2]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on



    %%%%
    figure('units', 'normalized', 'outerposition', [0 0 1 1]);
    subplot(1, 2, 1)
    plot(out.w_f)
    title("Front wheel angular velocity")
    ylabel("[rad/s]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on
    
    subplot(1, 2, 2)
    plot(out.w_r)
    title("Rear wheel angular velocity")
    ylabel("[rad/s]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on

    %%%%
    figure('units', 'normalized', 'outerposition', [0 0 1 1]);
    subplot(1, 2, 1)
    plot(out.lambda_f)
    title("Slip ratio front")
    ylabel("[]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on
    
    subplot(1, 2, 2)
    plot(out.lambda_r)
    title("Slip ratio rear")
    ylabel("[]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on
    
    
    
    %%%%
    figure('units', 'normalized', 'outerposition', [0 0 1 1]);
    subplot(1, 2, 1)
    plot(out.mu_f)
    title("Front coefficient of friction")
    ylabel("[]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on
    
    subplot(1, 2, 2)
    plot(out.mu_r)
    title("Rear coefficient of friction")
    ylabel("[]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on


    %%%%
    figure('units', 'normalized', 'outerposition', [0 0 1 1]);
    subplot(1, 2, 1)
    plot(out.TB_f)
    title("Front brake torque")
    ylabel("[N*m]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on
    
    subplot(1, 2, 2)
    plot(out.TB_r)
    title("Rear brake torque")
    ylabel("[N*m]", 'Rotation', 0, 'HorizontalAlignment', 'right')
    grid on


end