"""Independent topology and envelope sanity checks, not sample equivalence."""
import numpy as np

def read(name):
    return np.loadtxt('.build/014/' + name + '.txt').reshape(19, 6144, 4)

for name in ('local', 'nuked'):
    data = read(name)[:, :, 0]
    steady = data[:, 512:4096]
    assert np.min(steady.std(axis=1)) > 50
    assert np.max(abs(data[:, -256:])) < 16
    assert len(set(row.tobytes() for row in steady[:6])) == 6
    assert len(set(row.tobytes() for row in steady[6:11])) == 5
    print(name, 'RMS', np.round(np.mean(steady**2, axis=1)**.5))
    print('peak bins', abs(np.fft.rfft(steady)).argmax(axis=1))
