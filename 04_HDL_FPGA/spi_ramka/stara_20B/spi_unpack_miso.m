function [ok, seq, v_acc, v_car, w_f, mu_f, w_r, mu_r] = spi_unpack_miso(f)
% Rozpakowanie ramki MISO po stronie STM32 (do bloku MATLAB Function).
% ok = true tylko gdy naglowek 0x5A i CRC8 sie zgadzaja; inaczej wyjscia = 0.
ok = (f(1) == uint8(hex2dec('5A'))) && (f(19) == crc8_calc(f(1:18)));
seq = f(2);
v_acc = single(0); v_car = single(0); w_f = single(0);
mu_f = single(0); w_r = single(0); mu_r = single(0);
if ok
    v_acc = single(double(typecast(u16(f(3:4)),  'int16')) * 2^-11);
    v_car = single(double(u16(f(5:6)))                      * 2^-10);
    w_f   = single(double(u32(f(7:10)))                     * 2^-24);
    mu_f  = single(double(typecast(u16(f(11:12)), 'int16')) * 2^-14);
    w_r   = single(double(u32(f(13:16)))                    * 2^-24);
    mu_r  = single(double(typecast(u16(f(17:18)), 'int16')) * 2^-14);
end
end

function x = u16(b)
x = bitor(bitshift(uint16(b(1)), 8), uint16(b(2)));
end

function x = u32(b)
x = bitor(bitor(bitshift(uint32(b(1)), 24), bitshift(uint32(b(2)), 16)), ...
          bitor(bitshift(uint32(b(3)), 8),  uint32(b(4))));
end
