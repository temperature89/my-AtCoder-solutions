S = input()
T = input()
U = input()

for i in range(2):
    for j in range(2):
        if S[i] + T[j] == U:
            print("Yes")
            exit()
print("No")