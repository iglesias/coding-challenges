from z3 import Real, Solver, sat

raw_var_names = set()

lines = []

for line in open(0):
    tokens = line.split()
    if tokens[2] == "between":
        raw_var_names.add(tokens[0])
        raw_var_names.add(tokens[3])
        raw_var_names.add(tokens[5])
        lines.append('2*{}_0 == {}_0 + {}_0'.format(tokens[0], tokens[3], tokens[5]))
        lines.append('2*{}_1 == {}_1 + {}_1'.format(tokens[0], tokens[3], tokens[5]))
    else:
        if tokens[2] == "at":
            raw_var_names.add(tokens[0])
            coordinates = tokens[3].split(',')
            lines.append('{}_0 == {}'.format(tokens[0], coordinates[0]))
            lines.append('{}_1 == {}'.format(tokens[0], coordinates[1]))
        else:
            raw_var_names.add(tokens[0])
            raw_var_names.add(tokens[-1])
            lines.append('{}_0 == {}_0{}'.format(tokens[0], tokens[-1], tokens[2].split(',')[0]))
            lines.append('{}_1 == {}_1{}'.format(tokens[0], tokens[-1], tokens[2].split(',')[1]))

var_names = set()
for raw_var_name in raw_var_names:
    for suffix in range(2):
        var_names.add('{}_{}'.format(raw_var_name, suffix))

z3_vars = {name: Real(name) for name in var_names}
constraints = [eval(line, {"__builtins__": None}, z3_vars) for line in lines]

s = Solver()
s.add(constraints)

if s.check() == sat:
    target_var = z3_vars['SHOVEL_0']
    print(f"{'SHOVEL_0'} =", s.model()[target_var])
    target_var = z3_vars['SHOVEL_1']
    print(f"{'SHOVEL_1'} =", s.model()[target_var])

    target_var = z3_vars['X_0']
    print(f"{'X_0'} =", s.model()[target_var])
    target_var = z3_vars['X_1']
    print(f"{'X_1'} =", s.model()[target_var])
