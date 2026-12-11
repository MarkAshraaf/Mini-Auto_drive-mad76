%% Particle filter

number_Particle = k * 10000;

% particle filter steady state
steady_state = 0;
steady_state1 = 0;
steady_state2 = 0;

% rng('shuffle');
rng('default');     % reproducibility

init_xvec = zeros(6, number_Particle);

% sampling    
gamma_min = - pi;
gamma_max = pi;

for i = 1 : number_Particle
    init_xvec(1, :) = rand(1, number_Particle) * a1total;
    init_xvec(2, :) = rand(1, number_Particle) * a2total;
    init_xvec(3, :) = gamma_min  + rand(1, number_Particle) * (gamma_max - gamma_min);
end

% weighting
init_wvec = zeros(1, number_Particle);

%% Multi-Object-Tracking(mot) 
if(mot == 1) 
    % parameter
    wstraight = 0.1;        % 0.1 boundary between straight and circular drives [ rad/s ]
    sigma_a = 50.0;         % 50 in Simulink, standard deviation da/dt [ m/s^3 ]
    sigma_kappa = 50.0;     % 50 in Simulink, standard deviation dkappa/dt [ 1/(ms) ]
    sigma_s = 0.001;         % standard deviation s1, s2 [ m ]
    
    % mehrere Partikel 
    xvec = zeros(6, number_Particle);
    
    T_a = P_dt;

    for i = 1 : number_Particle
    
        xm = init_xvec;
    
        daDis = normrnd(0, sigma_a);
        dkDis = normrnd(0, sigma_kappa);
        s0Dis = normrnd(0, sigma_s);
        s1Dis = normrnd(0, sigma_s);
  
        xvec(5, i) = xm(5, i) + T_a * daDis;                      % acceleration
        xvec(6, i) = xm(6, i) + T_a * dkDis;                      % curvature
        xvec(4, i) = xm(4, i) + T_a * xvec(5, i);                 % speed
        xvec(3, i) = xm(3, i) + T_a * xvec(4, i) * xvec(6, i);    % yaw angle
        
        if(abs(xvec(6, i)) >= wstraight)
            xvec(1, i) = xm(1, i) + (-sin(xm(3, i)) + sin(xvec(3, i))) / xvec(6, i);    % Position s0
            xvec(2, i) = xm(2, i) + (cos(xm(3, i)) - cos(xvec(3, i))) / xvec(6, i);     % Position s1
        else
            xvec(1, i) = xm(1, i) + T_a * xvec(4, i) * cos(xm(3, i));
            xvec(2, i) = xm(2, i) + T_a * xvec(4, i) * sin(xm(3, i));
        end
        
        xvec(1, i) = xvec(1, i) + s0Dis;
        xvec(2, i) = xvec(2, i) + s1Dis;
    end
    
    % init index
    start_index = 1;
    idx = zeros(1,number_Particle);
    for i = 1 : k
        for index = start_index : start_index - 1 + number_Particle/k   % number_Partikel muss durch k teilbar sein
            idx(index) = i;
        end
        start_index = index + 1;
    end
    
    % weighting
    wnew = zeros(1, number_Particle);
    distErr = zeros(1, number_Particle);
    weighting = zeros(1, number_Particle);

    % car0
    z(1).s(1) = P_p_s10;
    z(1).s(2) = P_p_s20;
    z(1).psi = P_p_psi0;
    
    % car1
    z(2).s(1) = P_p_s11;
    z(2).s(2) = P_p_s21;
    z(2).psi = P_p_psi1;
    
    % car2
    z(3).s(1) = P_p_s12;
    z(3).s(2) = P_p_s22;
    z(3).psi = P_p_psi2;
    
    for i = 1 : k
        for index = 1 : number_Particle
            cluster = idx(index);
    
            if (cluster == i)
                distErr(index) = sqrt((xvec(1, index) - z(i).s(1)) * (xvec(1, index) - z(i).s(1)) + (xvec(2, index) - z(i).s(2)) * (xvec(2, index) - z(i).s(2)));
                wnew(index) = normpdf(distErr(1, index), 0, 0.01);
                if(abs(xvec(4, index)) < 0.3)            % for observability at low speed
                    diff_rad = xvec(3, index) - z(i).psi;
                    psiErr = diff_rad - 2 * pi * floor(diff_rad / (2.0 * pi) + 0.5); 
                    wnew(index) = wnew(index) * normpdf(psiErr, 0, 0.2);
                end
                 weighting(index) = max(init_wvec(index), wnew(index));
            end
        end
    
    end
    
    % resampling
      % first weight per cluster 
       first_cluster_weight = zeros(1,k);
       wtot_cluster = zeros(1,k);
        for i = 1 : k
            cnt_cluster_weight = 0;     
            for index = 1 : number_Particle
                if(idx(index) == i)
                    
                    if(cnt_cluster_weight == 0)
                        first_cluster_weight(1,i) = weighting(index);
                    end
                    wtot_cluster(i) = wtot_cluster(i) + weighting(1, index);
                end
            end
        end
    
        % low variance resampling
        cluster_size = zeros(1,k);
        clustering = cell(1,k);
        cluster_new = cell(1,k);
        weight = cell(1,k);
    
        for i = 1 : k
            clustering{i} = zeros(6,number_Particle/k);
            cluster_new{i} = zeros(6,number_Particle/k);
            weight{i} = zeros(1,number_Particle/k);
        end
    
         indexcnt = ones(1,k);
        for j = 1 : number_Particle
            for i = 1 : k
                if(idx(j) == i)
                    index = indexcnt(i);
                    clustering{i}(:,index) = xvec(:,j);
                    weight{i}(1,index) = weighting(j);
                    indexcnt(i) = indexcnt(i) + 1;
                end
            end
        end
    
        for j = 1 : k
            resampleDis = unifrnd(0, 1 / number_Particle/k);
            c = first_cluster_weight(j) / wtot_cluster(j);
    
            i = 1;
    
            for m = 1 : number_Particle/k
                    u =  resampleDis + (m-1) / number_Particle/k;
                    while(u > c && i < number_Particle/k)
                        i = i + 1;
                        c = c + weight{j}(i) / wtot_cluster(j);
                    end
                    cluster_new{j}(:,m) = clustering{j}(:,i);
            end
        end
    
        init_xvec = cell2mat(cluster_new);
end



     
   

