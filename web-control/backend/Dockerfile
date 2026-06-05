FROM node:20-alpine

WORKDIR /app

COPY node_modules ./node_modules
COPY package.json ./
COPY src/ ./src/

EXPOSE 3001

CMD ["node", "src/index.js"]
