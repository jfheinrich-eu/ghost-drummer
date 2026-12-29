'use strict'

const test = require('node:test')
const assert = require('node:assert/strict')
const resolve = require('../.github/scripts/label-targets.cjs')

const repo = {id: 1}
const fork = {id: 2, owner: {login: 'contributor'}}
const head = {repo: fork, ref: 'fix/one', sha: 'a'.repeat(40)}
const pr = {number: 7, state: 'open', draft: true, base: {repo}, head}
const run = {
  repository: repo, path: '.github/workflows/commit-policy.yml', event: 'pull_request',
  head_repository: fork, head_branch: head.ref, head_sha: head.sha, pull_requests: []
}
const github = {
  rest: {pulls: {get: async () => ({data: pr})}},
  paginate: async (_, query) => {
    assert.equal(query.head, 'contributor:fix/one')
    return [pr, pr, {...pr, number: 8}, {...pr, state: 'closed', number: 9},
      {...pr, number: 10, head: {...head, repo}}, {...pr, number: 11, base: {repo: fork}},
      {...pr, number: 12, head: {...head, ref: 'other'}}, {...pr, number: '13'}]
  }
}
const automatic = changes => resolve(github, {
  eventName: 'workflow_run', payload: {repository: repo, workflow_run: {...run, ...changes}}
})
const manual = pr_number => resolve(github, {
  eventName: 'workflow_dispatch', payload: {repository: repo, inputs: {pr_number}}
})

test('resolve fork drafts by source even after failed validation', async () => {
  assert.deepEqual(await automatic({conclusion: 'failure'}), [7, 8])
})
test('ignore stale, unrelated or incomplete events', async () => {
  for (const change of [{event: 'push'}, {path: 'other'}, {head_sha: 'b'.repeat(40)},
    {head_sha: 'bad'}, {repository: fork}, {head_repository: null}]) {
    assert.deepEqual(await automatic(change), [])
  }
})
test('allow only an existing open manual target', async () => {
  assert.deepEqual(await manual('7'), [7])
  for (const value of ['0', '07', '7\n8', '-1', '8', '1e4', ' 7', '99999999999']) {
    await assert.rejects(manual(value))
  }
})
