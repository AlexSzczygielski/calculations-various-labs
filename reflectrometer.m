clc; clear; close all;

data = readmatrix("AS_m_csv.csv");

format short e;

a = figure('Name', "Reflectometer values (Hard. Avg.: x128, Soft. Avg.: x5, Imp. Width: 5us)");
    grid on;
    plot(data(:,1), data(:,2));
    grid on;

    xlabel('time [S]'); ylabel('Power [nW]');
    title('Reflectometer readings');

    Watts = data(:,2) * 1e-9;
    DB = 10 * log10(Watts);

    MWatts = data(:,2) * 1e-6;      % nW → mW
    DBM = 10 * log10(MWatts);

b = figure('Name', "Reflectometer values in db (Hard. Avg.: x128, Soft. Avg.: x5, Imp. Width: 5us)");
    plot(data(:, 1), DB(:, 1) );
    grid on;
    xlabel('time'); ylabel('Power [db]');
    title("db");
c = figure('Name', "Reflectometer values in dbm (Hard. Avg.: x128, Soft. Avg.: x5, Imp. Width: 5us)");
    plot(data(:, 1), DBM(:, 1) );
    grid on;
    xlabel('time'); ylabel('Power [dbm]');
    title('dbm');

saveas(a, "original.svg");
saveas(b, "db.svg");
saveas(c, "dbm.svg");
