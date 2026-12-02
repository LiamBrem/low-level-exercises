class Solution:
    def smallestStringWithSwaps(self, s: str, pairs: list[list[int]]) -> str:
        adj = defaultdict(list)

        for a, b in pairs:
            adj[a].append(b)
            adj[b].append(a)

        res = [""] * len(s)

        for i in range(len(s)):
            if res[i] != "":
                continue

            characters = []
            positions = []

            seen = set([i])

            q = deque([i])

            while q:
                pos = q.popleft()

                characters.append(s[pos])
                positions.append(pos)

                for nextPos in adj[pos]:
                    if nextPos not in seen:
                        seen.add(nextPos)
                        q.append(nextPos)

            characters.sort()
            positions.sort()
            
            for i in range(len(positions)):
                res[positions[i]] = characters[i]


        return "".join(res)


