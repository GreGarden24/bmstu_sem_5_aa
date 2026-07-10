def linear_list_find(list, elem):
    N = len(list)
    i = 0
    while i < N and list[i] != elem:
        i += 1

    if i < N:
        return i, i + 1
    else:
        return -1, i + 1