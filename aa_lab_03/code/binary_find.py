def binary_list_find(list, elem):
    N = len(list)
    left, right = 0, N - 1
    cmp = 0

    while left <= right:
        i = (left + right) // 2
        cmp += 1

        if elem == list[i]:
            return i, cmp
        elif elem < list[i]:
            cmp += 1
            right = i - 1
        else:
            cmp += 1
            left = i + 1
    
    return -1, cmp